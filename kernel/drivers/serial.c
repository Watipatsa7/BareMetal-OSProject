#include <kernel/io.h>
#include <kernel/types.h>
#include <stddef.h>

#define COM1 0x3F8

static int serial_inited = 0;

static int is_transmit_empty(void) {
  return inb(COM1 + 5) & 0x20;
}

void serial_init(void) {
  outb(COM1 + 1, 0x00);    // Disable interrupts
  outb(COM1 + 3, 0x80);    // Enable DLAB
  outb(COM1 + 0, 0x03);    // Divisor low  (38400 baud)
  outb(COM1 + 1, 0x00);    // Divisor high
  outb(COM1 + 3, 0x03);    // 8 bits, no parity, one stop bit
  outb(COM1 + 2, 0xC7);    // Enable FIFO, clear, 14-byte threshold
  outb(COM1 + 4, 0x0B);    // IRQs enabled, RTS/DSR set
  serial_inited = 1;
}

void serial_putc(char c) {
  if (!serial_inited) serial_init();
  while (!is_transmit_empty()) { }
  outb(COM1, (u8)c);
}

void serial_write(const char *s, size_t n) {
  for (size_t i = 0; i < n; i++) serial_putc(s[i]);
}
