#include <kernel/interrupts.h>
#include <kernel/types.h>

typedef struct __attribute__((packed)) {
  u16 offset_lo;
  u16 selector;
  u8 ist;
  u8 type_attr;
  u16 offset_mid;
  u32 offset_hi;
  u32 zero;
} idt_entry_t;

typedef struct __attribute__((packed)) {
  u16 limit;
  u64 base;
} idtr_t;

static idt_entry_t idt[256];

extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);

extern void irq0(void);
extern void irq1(void);

extern void isr128(void);

static void idt_set_gate(u8 vec, void (*isr)(void), u8 type_attr) {
  u64 addr = (u64)isr;
  idt[vec].offset_lo = (u16)(addr & 0xFFFF);
  idt[vec].selector = 0x08; /* kernel code segment */
  idt[vec].ist = 0;
  idt[vec].type_attr = type_attr;
  idt[vec].offset_mid = (u16)((addr >> 16) & 0xFFFF);
  idt[vec].offset_hi = (u32)((addr >> 32) & 0xFFFFFFFF);
  idt[vec].zero = 0;
}

void idt_init(void) {
  for (u32 i = 0; i < 256; i++) {
    idt_set_gate((u8)i, isr0, 0x8E);
  }

  void (*ex[32])(void) = {
    isr0,isr1,isr2,isr3,isr4,isr5,isr6,isr7,
    isr8,isr9,isr10,isr11,isr12,isr13,isr14,isr15,
    isr16,isr17,isr18,isr19,isr20,isr21,isr22,isr23,
    isr24,isr25,isr26,isr27,isr28,isr29,isr30,isr31
  };
  for (u8 v = 0; v < 32; v++) idt_set_gate(v, ex[v], 0x8E);

  idt_set_gate(32, irq0, 0x8E);
  idt_set_gate(33, irq1, 0x8E);

  /* Syscall vector 0x80 (interrupt gate). DPL could be 3 for user mode later. */
  idt_set_gate(0x80, isr128, 0xEE);

  idtr_t idtr = {
    .limit = (u16)(sizeof(idt) - 1),
    .base = (u64)&idt[0],
  };
  __asm__ volatile ("lidt %0" : : "m"(idtr));
}

void interrupts_enable(void) {
  __asm__ volatile ("sti");
}

void interrupts_disable(void) {
  __asm__ volatile ("cli");
}
