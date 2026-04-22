SHELL := bash

ARCH            := x86_64
BUILD_DIR       := build
ISO_DIR         := $(BUILD_DIR)/isofiles
KERNEL_BIN      := $(BUILD_DIR)/kernel.elf
ISO_IMAGE       := $(BUILD_DIR)/baremetal.iso

# Toolchain: prefer a cross-compiler if you have one (recommended).
CROSS ?= x86_64-elf-
CC     := $(if $(shell command -v $(CROSS)gcc 2>/dev/null),$(CROSS)gcc,gcc)
LD     := $(if $(shell command -v $(CROSS)ld 2>/dev/null),$(CROSS)ld,ld)
AS     := nasm
OBJCOPY:= $(if $(shell command -v $(CROSS)objcopy 2>/dev/null),$(CROSS)objcopy,objcopy)

CFLAGS := -std=gnu11 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-omit-frame-pointer \
          -fcf-protection=none \
          -mno-red-zone -mcmodel=kernel -m64 -mno-mmx -mno-sse -mno-sse2 -fno-tree-vectorize \
          -O2 -g3 -Wall -Wextra -Wno-unused-parameter \
          -Ikernel/include

LDFLAGS := -nostdlib -z max-page-size=0x1000 -T linker.ld

ASMFLAGS := -f elf64 -g -F dwarf

QEMU := qemu-system-x86_64
QEMU_BASE_FLAGS := -m 256M -cpu qemu64 -machine pc -no-reboot -no-shutdown -d guest_errors
QEMU_GUI_FLAGS := $(QEMU_BASE_FLAGS)
QEMU_HEADLESS_FLAGS := $(QEMU_BASE_FLAGS) -serial stdio -monitor none -display none

KERNEL_C_SRCS := $(shell find kernel -name '*.c')
KERNEL_ASM_SRCS := $(shell find kernel -name '*.S')
BOOT_ASM_SRCS := $(shell find boot -name '*.asm')

KERNEL_C_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(KERNEL_C_SRCS))
KERNEL_ASM_OBJS := $(patsubst %.S,$(BUILD_DIR)/%.S.o,$(KERNEL_ASM_SRCS))
BOOT_ASM_OBJS := $(patsubst %.asm,$(BUILD_DIR)/%.o,$(BOOT_ASM_SRCS))

.PHONY: all clean iso run run-headless run-gdb gdb

all: $(KERNEL_BIN)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.S.o: %.S
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.asm
	mkdir -p $(dir $@)
	$(AS) $(ASMFLAGS) $< -o $@

$(KERNEL_BIN): $(BUILD_DIR) $(BOOT_ASM_OBJS) $(KERNEL_C_OBJS) $(KERNEL_ASM_OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BOOT_ASM_OBJS) $(KERNEL_C_OBJS) $(KERNEL_ASM_OBJS)

iso: $(ISO_IMAGE)

$(ISO_IMAGE): $(KERNEL_BIN) iso/boot/grub/grub.cfg
	rm -rf $(ISO_DIR)
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL_BIN) $(ISO_DIR)/boot/kernel.elf
	cp iso/boot/grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO_IMAGE) $(ISO_DIR) >/dev/null
	@echo "Built ISO: $(ISO_IMAGE)"

run: iso
	$(QEMU) $(QEMU_GUI_FLAGS) -cdrom $(ISO_IMAGE)

run-headless: iso
	$(QEMU) $(QEMU_HEADLESS_FLAGS) -cdrom $(ISO_IMAGE)

run-gdb: iso
	$(QEMU) $(QEMU_HEADLESS_FLAGS) -S -s -cdrom $(ISO_IMAGE)

gdb:
	@echo "In another terminal run: make run-gdb"
	$(CROSS)gdb -ex "target remote :1234" -ex "symbol-file $(KERNEL_BIN)"

clean:
	rm -rf $(BUILD_DIR)
