#include <kernel/io.h>
#include <kernel/pic.h>

#define PIC1         0x20
#define PIC2         0xA0
#define PIC1_COMMAND PIC1
#define PIC1_DATA    (PIC1+1)
#define PIC2_COMMAND PIC2
#define PIC2_DATA    (PIC2+1)

#define ICW1_INIT    0x10
#define ICW1_ICW4    0x01
#define ICW4_8086    0x01

void pic_init(void) {
  /* Start init sequence (cascade mode) */
  outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
  io_wait();
  outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
  io_wait();

  /* Remap offsets */
  outb(PIC1_DATA, 0x20);
  io_wait();
  outb(PIC2_DATA, 0x28);
  io_wait();

  /* Tell master PIC there is a slave PIC at IRQ2 */
  outb(PIC1_DATA, 0x04);
  io_wait();
  /* Tell slave PIC its cascade identity */
  outb(PIC2_DATA, 0x02);
  io_wait();

  outb(PIC1_DATA, ICW4_8086);
  io_wait();
  outb(PIC2_DATA, ICW4_8086);
  io_wait();

  /* Mask all IRQs initially */
  outb(PIC1_DATA, 0xFF);
  outb(PIC2_DATA, 0xFF);
}

void pic_set_mask(unsigned irq, int masked) {
  uint16_t port = (irq < 8) ? PIC1_DATA : PIC2_DATA;
  uint8_t value = inb(port);
  unsigned bit = (irq < 8) ? irq : (irq - 8);
  if (masked) value |= (1u << bit);
  else value &= ~(1u << bit);
  outb(port, value);
}

void pic_eoi(unsigned irq) {
  if (irq >= 8) outb(PIC2_COMMAND, 0x20);
  outb(PIC1_COMMAND, 0x20);
}
