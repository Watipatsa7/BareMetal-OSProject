; Multiboot2 + long mode entry (GRUB loads us in 32-bit protected mode)
; NASM syntax.

BITS 32

SECTION .multiboot2_header
align 8
multiboot2_header:
  dd 0xE85250D6                ; magic
  dd 0                          ; architecture (i386)
  dd multiboot2_header_end - multiboot2_header
  dd -(0xE85250D6 + 0 + (multiboot2_header_end - multiboot2_header))

  ; End tag
  dw 0
  dw 0
  dd 8
multiboot2_header_end:

SECTION .text
global _start
extern kmain

_start:
  cli
  mov esp, boot_stack_top

  ; Build page tables for identity mapping first 1GiB using 2MiB pages.
  ; PML4[0] -> PDPT, PDPT[0] -> PD, PD entries are 2MiB pages.
  mov eax, pdpt
  or eax, 0x003                 ; present | writable
  mov [pml4 + 0], eax
  mov dword [pml4 + 4], 0

  mov eax, pd
  or eax, 0x003
  mov [pdpt + 0], eax
  mov dword [pdpt + 4], 0

  xor ecx, ecx                  ; page index
.map_pd:
  mov eax, ecx
  shl eax, 21                   ; 2MiB * index
  or eax, 0x083                 ; present|writable|PS
  mov [pd + ecx*8], eax
  mov dword [pd + ecx*8 + 4], 0
  inc ecx
  cmp ecx, 512                  ; 512 * 2MiB = 1GiB
  jne .map_pd

  ; Load 64-bit GDT (minimal).
  lgdt [gdt64_ptr]

  ; Enable PAE
  mov eax, cr4
  or eax, (1 << 5)
  mov cr4, eax

  ; Load PML4 into CR3
  mov eax, pml4
  mov cr3, eax

  ; Enable long mode (EFER.LME)
  mov ecx, 0xC0000080           ; IA32_EFER
  rdmsr
  or eax, (1 << 8)
  wrmsr

  ; Enable paging (CR0.PG) and protection (CR0.PE already on).
  mov eax, cr0
  or eax, (1 << 31)
  mov cr0, eax

  ; Far jump to 64-bit code segment to activate long mode.
  jmp 0x08:long_mode_start

BITS 64
long_mode_start:
  mov ax, 0x10
  mov ds, ax
  mov es, ax
  mov ss, ax
  mov fs, ax
  mov gs, ax

  lea rsp, [stack_top]
  xor rbp, rbp

  ; Call C kernel entry.
  call kmain

.hang:
  cli
  hlt
  jmp .hang

align 16
gdt64:
  dq 0
  dq 0x00AF9A000000FFFF         ; 0x08: 64-bit code
  dq 0x00AF92000000FFFF         ; 0x10: 64-bit data
gdt64_end:

gdt64_ptr:
  dw gdt64_end - gdt64 - 1
  dq gdt64

SECTION .bss
align 4096
pml4:  resb 4096
pdpt:  resb 4096
pd:    resb 4096

align 16
boot_stack: resb 4096
boot_stack_top:

align 16
stack: resb 16384
stack_top:
