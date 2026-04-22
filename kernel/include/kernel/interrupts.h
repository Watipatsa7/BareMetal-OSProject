#pragma once

#include <kernel/types.h>

typedef struct isr_frame {
  u64 r15, r14, r13, r12, r11, r10, r9, r8;
  u64 rsi, rdi, rbp, rdx, rcx, rbx, rax;
  u64 int_no;
  u64 err_code;
  u64 rip, cs, rflags;
} isr_frame_t;

void idt_init(void);
void interrupts_enable(void);
void interrupts_disable(void);

void isr_dispatch(isr_frame_t *frame);
