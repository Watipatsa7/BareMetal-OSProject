#include <kernel/console.h>
#include <kernel/sched.h>
#include <kernel/string.h>

#define MAX_TASKS 8
#define STACK_SIZE 16384

/* Used by ISR assembly to perform the actual switch on return. */
volatile u8  sched_do_switch = 0;
volatile u64 sched_next_rsp = 0;

static task_t tasks[MAX_TASKS];
static u8 stacks[MAX_TASKS][STACK_SIZE] __attribute__((aligned(16)));

static task_t *cur = 0;
static u32 next_id = 1;
static volatile u64 ticks = 0;

u64 sched_ticks(void) {
  return ticks;
}

task_t *sched_current(void) {
  return cur;
}

static task_t *pick_next(void) {
  if (!cur) {
    for (u32 i = 0; i < MAX_TASKS; i++) if (tasks[i].state == TASK_READY) return &tasks[i];
    return 0;
  }

  u32 start = (u32)(cur - tasks);
  for (u32 off = 1; off <= MAX_TASKS; off++) {
    u32 i = (start + off) % MAX_TASKS;
    if (tasks[i].state == TASK_READY) return &tasks[i];
  }
  /* If nothing else is ready, keep running current if it's runnable. */
  if (cur->state == TASK_RUNNING || cur->state == TASK_READY) return cur;
  return 0;
}

static void request_switch_to(task_t *next) {
  if (!next || next == cur) return;
  sched_next_rsp = next->rsp;
  sched_do_switch = 1;
  if (cur && cur->state == TASK_RUNNING) cur->state = TASK_READY;
  next->state = TASK_RUNNING;
  cur = next;
}

__attribute__((noreturn)) static void task_trampoline(task_t *t) {
  t->entry(t->arg);
  for (;;)
    __asm__ volatile ("int $0x80" : : "a"(3) : "memory"); /* SYS_exit */
}

task_t *task_create(const char *name, task_entry_t entry, void *arg) {
  for (u32 i = 0; i < MAX_TASKS; i++) {
    if (tasks[i].state != TASK_UNUSED) continue;

    tasks[i].id = next_id++;
    tasks[i].state = TASK_READY;
    tasks[i].name = name;
    tasks[i].entry = entry;
    tasks[i].arg = arg;

    /* Build an initial interrupt-return frame on this task's stack so that
       when the scheduler switches to it, the ISR epilogue iretq lands in
       task_trampoline with rdi = &task. */
    u8 *stack_top = &stacks[i][STACK_SIZE];
    u64 *sp = (u64*)stack_top;

    /* iret frame (rip, cs, rflags) */
    *(--sp) = 0x0000000000000202ull;        /* rflags: IF=1 */
    *(--sp) = 0x0000000000000008ull;        /* cs */
    *(--sp) = (u64)(uintptr_t)task_trampoline; /* rip */

    /* int_no, err_code (popped by add rsp,16 in ISR) */
    *(--sp) = 0; /* err */
    *(--sp) = 0; /* vec */

    /* General regs in reverse pop order used by isr.S.
       Pop order: r15..rax, so we push rax..r15 here. */
    *(--sp) = 0; /* rax */
    *(--sp) = 0; /* rbx */
    *(--sp) = 0; /* rcx */
    *(--sp) = 0; /* rdx */
    *(--sp) = 0; /* rbp */
    *(--sp) = (u64)(uintptr_t)&tasks[i]; /* rdi = task* */
    *(--sp) = 0; /* rsi */
    *(--sp) = 0; /* r8 */
    *(--sp) = 0; /* r9 */
    *(--sp) = 0; /* r10 */
    *(--sp) = 0; /* r11 */
    *(--sp) = 0; /* r12 */
    *(--sp) = 0; /* r13 */
    *(--sp) = 0; /* r14 */
    *(--sp) = 0; /* r15 */

    tasks[i].rsp = (u64)(uintptr_t)sp;
    return &tasks[i];
  }
  return 0;
}

void sched_init(void) {
  memset(tasks, 0, sizeof(tasks));
  cur = 0;
  next_id = 1;
  ticks = 0;
}

void sched_on_timer(isr_frame_t *frame) {
  ticks++;
  if (cur) {
    cur->rsp = (u64)(uintptr_t)frame;
    if (cur->state == TASK_RUNNING) cur->state = TASK_READY;
  }
  task_t *next = pick_next();
  if (!next) return;
  next->rsp = next->rsp; /* keep */
  request_switch_to(next);
}

void sched_yield(isr_frame_t *frame) {
  if (cur) cur->rsp = (u64)(uintptr_t)frame;
  task_t *next = pick_next();
  request_switch_to(next);
}

void sched_exit_current(isr_frame_t *frame) {
  if (!cur) return;
  cur->state = TASK_ZOMBIE;
  cur->rsp = (u64)(uintptr_t)frame;
  task_t *next = pick_next();
  request_switch_to(next);
}
