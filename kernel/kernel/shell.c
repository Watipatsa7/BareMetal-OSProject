#include <kernel/console.h>
#include <kernel/keyboard.h>
#include <kernel/sched.h>
#include <kernel/string.h>
#include <kernel/types.h>
#include <kernel/demo.h>

#include "userapi.h"

static void put(const char *s) {
  sys_write(s, strlen(s));
}

static void cmd_help(void) {
  put(
    "commands:\n"
    "  help        - this help\n"
    "  clear       - clear screen\n"
    "  ps          - list tasks\n"
    "  demo        - spawn demo printer\n"
  );
}

static void cmd_ps(void) {
  put("ps: (simple build)\n");
  task_t *t = sched_current();
  if (!t) { put("  <no current task>\n"); return; }
  put("  current: ");
  put(t->name ? t->name : "(unnamed)");
  put("\n");
}

static void run_line(const char *line) {
  if (line[0] == 0) return;
  if (!strcmp(line, "help")) { cmd_help(); return; }
  if (!strcmp(line, "clear")) { console_clear(); return; }
  if (!strcmp(line, "ps")) { cmd_ps(); return; }
  if (!strcmp(line, "demo")) { sys_spawn(demo_task, 0); return; }
  put("unknown command. try 'help'.\n");
}

void shell_task(void *arg) {
  (void)arg;
  put("BareMetal shell. Type 'help'.\n");

  char line[128];
  size_t n = 0;
  put("> ");

  for (;;) {
    int ch = keyboard_getc_nonblock();
    if (ch < 0) ch = keyboard_poll_nonblock();
    if (ch < 0) {
      continue;
    }

    char c = (char)ch;
    if (c == '\r') c = '\n';

    if (c == '\n') {
      console_putc('\n');
      line[n] = 0;
      run_line(line);
      n = 0;
      put("> ");
      continue;
    }

    if (c == '\b') {
      if (n) {
        n--;
        console_putc('\b');
      }
      continue;
    }

    if (n + 1 < sizeof(line)) {
      line[n++] = c;
      console_putc(c);
    }
  }
}

/* demo_task lives in demo.c */
