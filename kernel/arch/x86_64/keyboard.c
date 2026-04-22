#include <kernel/io.h>
#include <kernel/keyboard.h>
#include <kernel/types.h>

/* Very small US QWERTY scancode set 1 map (no modifiers). */
static const char scancode_map[128] = {
  0,  27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
  '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
  'a','s','d','f','g','h','j','k','l',';','\'','`', 0,'\\',
  'z','x','c','v','b','n','m',',','.','/', 0, '*', 0, ' ',
};

#define KBD_BUF_SZ 256
static volatile char kbd_buf[KBD_BUF_SZ];
static volatile u32 kbd_r = 0;
static volatile u32 kbd_w = 0;

static void buf_put(char c) {
  u32 next = (kbd_w + 1) % KBD_BUF_SZ;
  if (next == kbd_r) return; /* drop on overflow */
  kbd_buf[kbd_w] = c;
  kbd_w = next;
}

int keyboard_getc_nonblock(void) {
  if (kbd_r == kbd_w) return -1;
  char c = kbd_buf[kbd_r];
  kbd_r = (kbd_r + 1) % KBD_BUF_SZ;
  return (int)(unsigned char)c;
}

int keyboard_poll_nonblock(void) {
  /* 8042 status port: bit0 means output buffer has data. */
  if ((inb(0x64) & 0x01u) == 0) return -1;
  u8 sc = inb(0x60);
  if (sc & 0x80) return -1; /* key release */
  if (sc >= 128) return -1;
  char c = scancode_map[sc];
  return c ? (int)(unsigned char)c : -1;
}

void keyboard_isr(void) {
  u8 sc = inb(0x60);
  if (sc & 0x80) return; /* key release */
  if (sc >= 128) return;
  char c = scancode_map[sc];
  if (c) buf_put(c);
}

void keyboard_init(void) {
  /* nothing needed: handled via IRQ1 */
}
