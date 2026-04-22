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
  pic_set_mask(0, 0); /* unmask PIT timer IRQ */
  pic_set_mask(1, 0); /* unmask keyboard IRQ */
  pit_init(100);
  keyboard_init();
  sched_init();

  interrupts_enable();
  /* Safe interactive mode: run shell directly so input works reliably. */
  shell_task(0);
  for (;;) {
    __asm__ volatile("hlt");
  }
}
