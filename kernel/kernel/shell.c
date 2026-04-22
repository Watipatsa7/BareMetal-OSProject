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
    "  ls          - list built-in runnable tasks/files\n"
    "  cat <name>  - show built-in file content\n"
    "  run <name>  - spawn built-in task\n"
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

static void cmd_ls(void) {
  put("tasks:\n");
  put("  demo\n");
  put("  idle\n");
  put("files:\n");
  put("  motd\n");
  put("  about\n");
}

static void cmd_cat(const char *name) {
  if (!name || name[0] == 0) {
    put("usage: cat <name>\n");
    return;
  }
  if (!strcmp(name, "motd")) {
    put("BareMetal OS shell\n");
    put("Try: help, ps, run demo\n");
    return;
  }
  if (!strcmp(name, "about")) {
    put("This is a small kernel with preemptive scheduling\n");
    put("and int 0x80 syscalls: write, spawn, exit.\n");
    return;
  }
  put("cat: no such file\n");
}

static void cmd_run(const char *name) {
  if (!name || name[0] == 0) {
    put("usage: run <task>\n");
    return;
  }
  if (!strcmp(name, "demo")) {
    long id = sys_spawn(demo_task, 0);
    if (id < 0) put("run: failed to spawn demo\n");
    return;
  }
  if (!strcmp(name, "idle")) {
    put("run: idle is already started at boot\n");
    return;
  }
  put("run: unknown task\n");
}

static void run_line(const char *line) {
  const char *arg = line;
  while (*arg && *arg != ' ') arg++;
  if (*arg == ' ') arg++;

  if (line[0] == 0) return;
  if (!strcmp(line, "help")) { cmd_help(); return; }
  if (!strcmp(line, "clear")) { console_clear(); return; }
  if (!strcmp(line, "ps")) { cmd_ps(); return; }
  if (!strcmp(line, "ls")) { cmd_ls(); return; }
  if (line[0] == 'c' && line[1] == 'a' && line[2] == 't' && (line[3] == 0 || line[3] == ' ')) { cmd_cat(arg); return; }
  if (line[0] == 'r' && line[1] == 'u' && line[2] == 'n' && (line[3] == 0 || line[3] == ' ')) { cmd_run(arg); return; }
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

    if (c == '\t') {
      continue;
    }

    if (n + 1 < sizeof(line)) {
      line[n++] = c;
      console_putc(c);
    }
  }
}

/* demo_task lives in demo.c */
