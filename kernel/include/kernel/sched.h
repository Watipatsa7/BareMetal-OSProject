#pragma once

#include <kernel/interrupts.h>
#include <kernel/types.h>

typedef void (*task_entry_t)(void *arg);

typedef enum {
  TASK_UNUSED = 0,
  TASK_READY,
  TASK_RUNNING,
  TASK_ZOMBIE,
} task_state_t;

typedef struct task {
  u32 id;
  task_state_t state;
  const char *name;
  u64 rsp;            /* saved interrupt stack frame pointer */
  task_entry_t entry;
  void *arg;
} task_t;

void sched_init(void);
task_t *task_create(const char *name, task_entry_t entry, void *arg);
task_t *sched_current(void);
u64 sched_ticks(void);

void sched_on_timer(isr_frame_t *frame);
void sched_yield(isr_frame_t *frame);
void sched_exit_current(isr_frame_t *frame);
