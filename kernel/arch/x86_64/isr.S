.intel_syntax noprefix

.section .text
.global isr0, isr1, isr2, isr3, isr4, isr5, isr6, isr7
.global isr8, isr9, isr10, isr11, isr12, isr13, isr14, isr15
.global isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23
.global isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
.global irq0, irq1
.global isr128

.extern isr_dispatch
.extern sched_do_switch
.extern sched_next_rsp

/* Macros: for exceptions without error code we push 0, then vector. */
.macro ISR_NOERR vec
  .global isr\vec
isr\vec:
  push 0
  push \vec
  jmp isr_common
.endm

/* For exceptions where CPU already pushed an error code, we only push vector. */
.macro ISR_ERR vec
  .global isr\vec
isr\vec:
  push \vec
  jmp isr_common_err
.endm

/* IRQs: push dummy err=0, then vector */
.macro IRQ vec, name
  .global \name
\name:
  push 0
  push \vec
  jmp isr_common
.endm

/* Syscall: push dummy err=0, vector=0x80 */
isr128:
  push 0
  push 128
  jmp isr_common

/* Common handler for entries that pushed (err, vec) */
isr_common:
  /* Stack (top): vec, err, RIP, CS, RFLAGS */
  push rax
  push rbx
  push rcx
  push rdx
  push rbp
  push rdi
  push rsi
  push r8
  push r9
  push r10
  push r11
  push r12
  push r13
  push r14
  push r15

  mov rdi, rsp
  call isr_dispatch

  /* If scheduler requested a context switch, swap stacks now. */
  mov al, byte ptr [sched_do_switch]
  test al, al
  jz .no_switch
  mov byte ptr [sched_do_switch], 0
  mov rsp, qword ptr [sched_next_rsp]
.no_switch:
  pop r15
  pop r14
  pop r13
  pop r12
  pop r11
  pop r10
  pop r9
  pop r8
  pop rsi
  pop rdi
  pop rbp
  pop rdx
  pop rcx
  pop rbx
  pop rax

  add rsp, 16 /* pop vec + err */
  iretq

/* Common handler for entries where CPU already pushed error code.
   Stack (top): vec, ERR, RIP, CS, RFLAGS */
isr_common_err:
  push rax
  push rbx
  push rcx
  push rdx
  push rbp
  push rdi
  push rsi
  push r8
  push r9
  push r10
  push r11
  push r12
  push r13
  push r14
  push r15

  mov rdi, rsp
  call isr_dispatch

  mov al, byte ptr [sched_do_switch]
  test al, al
  jz .no_switch2
  mov byte ptr [sched_do_switch], 0
  mov rsp, qword ptr [sched_next_rsp]
.no_switch2:
  pop r15
  pop r14
  pop r13
  pop r12
  pop r11
  pop r10
  pop r9
  pop r8
  pop rsi
  pop rdi
  pop rbp
  pop rdx
  pop rcx
  pop rbx
  pop rax

  add rsp, 16
  iretq

/* Exceptions */
ISR_NOERR 0
ISR_NOERR 1
ISR_NOERR 2
ISR_NOERR 3
ISR_NOERR 4
ISR_NOERR 5
ISR_NOERR 6
ISR_NOERR 7
ISR_ERR   8
ISR_NOERR 9
ISR_ERR   10
ISR_ERR   11
ISR_ERR   12
ISR_ERR   13
ISR_ERR   14
ISR_NOERR 15
ISR_NOERR 16
ISR_ERR   17
ISR_NOERR 18
ISR_NOERR 19
ISR_NOERR 20
ISR_NOERR 21
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_NOERR 29
ISR_NOERR 30
ISR_NOERR 31

/* IRQ0 timer -> vector 32, IRQ1 keyboard -> vector 33 */
IRQ 32, irq0
IRQ 33, irq1
