#include <kernel/sched.h>
#include <kernel/string.h>
#include <kernel/types.h>

#include "userapi.h"

void demo_task(void *arg) {
  (void)arg;
  for (;;) {
    u64 t = sched_ticks();

    char tmp[32];
    int i = 0;
    if (t == 0) tmp[i++] = '0';
    while (t && i < (int)sizeof(tmp)) { tmp[i++] = '0' + (t % 10); t /= 10; }

    char msg[64];
    int p = 0;
    const char *prefix = "[demo tick ";
    for (size_t k = 0; k < strlen(prefix); k++) msg[p++] = prefix[k];
    while (i--) msg[p++] = tmp[i];
    msg[p++] = ']';
    msg[p++] = '\n';

    sys_write(msg, (size_t)p);

    u64 start = sched_ticks();
    while (sched_ticks() - start < 50) { __asm__ volatile ("hlt"); }
  }
}
