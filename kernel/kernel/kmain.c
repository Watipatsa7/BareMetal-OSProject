#include <kernel/console.h>
#include <kernel/demo.h>
#include <kernel/idle.h>
#include <kernel/interrupts.h>
#include <kernel/keyboard.h>
#include <kernel/pic.h>
#include <kernel/pit.h>
#include <kernel/sched.h>
#include <kernel/serial.h>
#include <kernel/shell.h>
#include <kernel/string.h>
#include <kernel/types.h>

void kmain(void) {
  console_init();
  serial_init();

  console_puts("BareMetal kernel: booted into x86_64 long mode.\n");
  serial_write("serial: hello from kernel\n", 26);

  idt_init();
  pic_init();
  pit_init(100);
  keyboard_init();
  sched_init();
  task_create("shell", shell_task, 0);
  task_create("demo", demo_task, 0);
  task_create("idle", idle_task, 0);

  interrupts_enable();
  for (;;) {
    __asm__ volatile("hlt");
  }
}
