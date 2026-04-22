#include <kernel/console.h>
#include <kernel/sched.h>
#include <kernel/syscall.h>
#include <kernel/types.h>

void syscall_handle(isr_frame_t *frame) {
  u64 n = frame->rax;
  switch (n) {
    case SYS_write: {
      const char *buf = (const char*)(uintptr_t)frame->rdi;
      size_t len = (size_t)frame->rsi;
      if (!buf) { frame->rax = (u64)-1; return; }
      console_write(buf, len);
      frame->rax = len;
      return;
    }
    case SYS_spawn: {
      task_entry_t entry = (task_entry_t)(uintptr_t)frame->rdi;
      void *arg = (void*)(uintptr_t)frame->rsi;
      task_t *t = task_create("spawned", entry, arg);
      frame->rax = t ? t->id : (u64)-1;
      return;
    }
    case SYS_exit: {
      sched_exit_current(frame);
      frame->rax = 0;
      return;
    }
    default:
      frame->rax = (u64)-1;
      return;
  }
}
