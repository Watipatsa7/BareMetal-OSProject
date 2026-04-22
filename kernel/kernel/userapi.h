#pragma once

#include <stddef.h>
#include <stdint.h>

static inline long sys_write(const char *buf, size_t len) {
  long ret;
  __asm__ volatile ("int $0x80"
                    : "=a"(ret)
                    : "a"(1), "D"(buf), "S"(len)
                    : "memory");
  return ret;
}

typedef void (*spawn_fn_t)(void *arg);

static inline long sys_spawn(spawn_fn_t fn, void *arg) {
  long ret;
  __asm__ volatile ("int $0x80"
                    : "=a"(ret)
                    : "a"(2), "D"(fn), "S"(arg)
                    : "memory");
  return ret;
}

__attribute__((noreturn)) static inline void sys_exit(void) {
  __asm__ volatile ("int $0x80" : : "a"(3) : "memory");
  __builtin_unreachable();
}
