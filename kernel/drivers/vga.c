#include <kernel/console.h>
#include <kernel/string.h>
#include <kernel/types.h>

static volatile u16 *const VGA = (u16*)0xB8000;
static const u8 VGA_W = 80;
static const u8 VGA_H = 25;

static u8 cur_x = 0;
static u8 cur_y = 0;
static u8 attr = 0x0F; /* white on black */

static inline u16 vga_entry(char c, u8 a) {
  return (u16)c | ((u16)a << 8);
}

static void scroll_if_needed(void) {
  if (cur_y < VGA_H) return;
  for (u32 y = 1; y < VGA_H; y++) {
    for (u32 x = 0; x < VGA_W; x++) {
      VGA[(y - 1) * VGA_W + x] = VGA[y * VGA_W + x];
    }
  }
  for (u32 x = 0; x < VGA_W; x++) {
    VGA[(VGA_H - 1) * VGA_W + x] = vga_entry(' ', attr);
  }
  cur_y = VGA_H - 1;
}

void console_clear(void) {
  for (u32 y = 0; y < VGA_H; y++) {
    for (u32 x = 0; x < VGA_W; x++) {
      VGA[y * VGA_W + x] = vga_entry(' ', attr);
    }
  }
  cur_x = 0;
  cur_y = 0;
}

void console_init(void) {
  console_clear();
}

void console_putc(char c) {
  if (c == '\n') {
    cur_x = 0;
    cur_y++;
    scroll_if_needed();
    return;
  }
  if (c == '\r') {
    cur_x = 0;
    return;
  }
  if (c == '\b') {
    if (cur_x > 0) {
      cur_x--;
    } else if (cur_y > 0) {
      cur_y--;
      cur_x = VGA_W - 1;
    } else {
      return;
    }
    VGA[cur_y * VGA_W + cur_x] = vga_entry(' ', attr);
    return;
  }
  VGA[cur_y * VGA_W + cur_x] = vga_entry(c, attr);
  cur_x++;
  if (cur_x >= VGA_W) {
    cur_x = 0;
    cur_y++;
    scroll_if_needed();
  }
}

void console_write(const char *s, size_t n) {
  for (size_t i = 0; i < n; i++) console_putc(s[i]);
}

void console_puts(const char *s) {
  console_write(s, strlen(s));
}
