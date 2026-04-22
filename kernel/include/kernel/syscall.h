#pragma once

#include <kernel/interrupts.h>

enum {
  SYS_write = 1,
  SYS_spawn = 2,
  SYS_exit  = 3,
};

void syscall_handle(isr_frame_t *frame);
