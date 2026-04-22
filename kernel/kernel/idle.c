#include <kernel/types.h>

void idle_task(void *arg) {
  (void)arg;
  for (;;) {
    __asm__ volatile ("hlt");
  }
}
