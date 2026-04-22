#include <kernel/io.h>
#include <kernel/pit.h>

void pit_init(uint32_t hz) {
  if (hz == 0) hz = 100;
  uint32_t divisor = 1193182u / hz;

  outb(0x43, 0x36);                /* channel 0, lobyte/hibyte, mode 3, binary */
  outb(0x40, (uint8_t)(divisor & 0xFF));
  outb(0x40, (uint8_t)((divisor >> 8) & 0xFF));
}
