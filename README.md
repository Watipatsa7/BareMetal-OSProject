## BareMetal OS Kernel (x86_64)

This is a small **bare‑metal x86_64 kernel** written in **C + small assembly stubs**. It boots via **GRUB (Multiboot2)**, enters **long mode**, prints to **VGA text** and **serial**, configures **IDT + PIC**, handles **timer + keyboard IRQs**, runs a **preemptive round‑robin scheduler** across multiple kernel tasks, and provides a tiny **`int 0x80` syscall** interface:

- **SYS_write**: write bytes to console
- **SYS_spawn**: create a new kernel task
- **SYS_exit**: terminate current task

The included demo starts:
- a **shell task** (interactive commands)
- a **demo task** (prints a tick counter periodically)
- an **idle task**

### Project layout

- `boot/boot.asm`: Multiboot2 header + switch to long mode
- `kernel/arch/x86_64/`: IDT/ISR stubs, PIC, PIT, keyboard
- `kernel/drivers/`: VGA + serial drivers
- `kernel/kernel/`: scheduler, syscalls, tasks (`shell`, `demo`, `idle`)
- `iso/boot/grub/grub.cfg`: GRUB config for ISO
- `linker.ld`: kernel linker script
- `Makefile`: build + ISO + QEMU run targets

### Requirements (recommended)

Use **Ubuntu / WSL** (recommended by the assignment).

Install:

```bash
sudo apt update
sudo apt install -y build-essential nasm grub-pc-bin xorriso qemu-system-x86 gdb
```

Recommended (cross compiler):
- `x86_64-elf-gcc`, `x86_64-elf-ld`, `x86_64-elf-gdb`

Build behavior:
- The Makefile prefers `x86_64-elf-*` tools when available.
- If they are not installed, it automatically falls back to host `gcc`/`ld`/`objcopy`.

### Build

```bash
make clean
make all
```

### Build ISO

```bash
make iso
```

Output: `build/baremetal.iso`

### Run in QEMU

```bash
make run
```

The kernel uses:
- **VGA text mode** for visible output
- **serial COM1** mapped to QEMU stdio (`-serial stdio`)

### Shell demo

When it boots, you should see a prompt:

- `help`
- `clear`
- `ps`
- `demo` (spawns another demo printer task)

### GDB debugging

Terminal 1:

```bash
make run-gdb
```

Terminal 2:

```bash
make gdb
```

### Notes / limitations (expected for a small teaching OS)

- Tasks are **kernel-mode threads** (ring 0). The syscall mechanism is implemented via `int 0x80` so you can later extend it to real user-mode if you want.
- Memory management is minimal (static stacks, identity-mapped early paging).
- Keyboard input is a small scancode→ASCII map (no modifiers).
