// demo_kill_getpid.c
#define _GNU_SOURCE
#include <errno.h>
#include <seccomp.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
  scmp_filter_ctx ctx = seccomp_init(SCMP_ACT_ALLOW);
  if (!ctx) {
    perror("seccomp_init");
    return 1;
  }

  if (seccomp_rule_add(ctx, SCMP_ACT_KILL_PROCESS, SCMP_SYS(write), 0) < 0) {
    perror("seccomp_rule_add");
    seccomp_release(ctx);
    return 1;
  }

  // Загружаем фильтр в ядро
  if (seccomp_load(ctx) < 0) {
    perror("seccomp_load");
    seccomp_release(ctx);
    return 1;
  }

  seccomp_release(ctx);

  fflush(stdout);

  (void)getpid();

  return 0;
}
