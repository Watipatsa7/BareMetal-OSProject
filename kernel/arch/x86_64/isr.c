#include <kernel/console.h>
#include <kernel/interrupts.h>
#include <kernel/keyboard.h>
#include <kernel/pic.h>
#include <kernel/sched.h>
#include <kernel/syscall.h>
#include <kernel/types.h>

void keyboard_isr(void);

static const char *exc_name(u64 n) {
  switch (n) {
    case 0: return "DE divide error";
    case 6: return "UD invalid opcode";
    case 13: return "GP general protection";
    case 14: return "PF page fault";
    default: return "exception";
  }
}

static void halt_forever(void) {
  for (;;) {
    __asm__ volatile ("cli; hlt");
  }
}

void isr_dispatch(isr_frame_t *f) {
  if (f->int_no == 0x80) {
    syscall_handle(f);
    return;
  }

  if (f->int_no < 32) {
    console_puts("\n[EXCEPTION] ");
    console_puts(exc_name(f->int_no));
    console_puts(" (vector=");
    /* tiny decimal print */
    char buf[4];
    buf[0] = '0' + (char)(f->int_no / 10);
    buf[1] = '0' + (char)(f->int_no % 10);
    buf[2] = ')';
    buf[3] = 0;
    console_puts(buf);
    console_puts("\nHalting.\n");
    halt_forever();
  }

  /* IRQs */
  switch (f->int_no) {
    case 32: /* timer */
      sched_on_timer(f);
      pic_eoi(0);
      return;
    case 33: /* keyboard */
      keyboard_isr();
      pic_eoi(1);
      return;
    default:
      /* spurious/unused */
      if (f->int_no >= 32 && f->int_no < 48) {
        pic_eoi((unsigned)(f->int_no - 32));
      }
      return;
  }
}
