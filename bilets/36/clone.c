#define _GNU_SOURCE
#include <sched.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#define STACK_SIZE (1024 * 1024)

static int thread_func(void *arg) {
  while (true) {
  }
  return 0;
}

int main() {
  void *stack = malloc(STACK_SIZE);
  if (!stack) {
    perror("malloc");
    return 1;
  }

  void *stack_top = (char *)stack + STACK_SIZE;

  int flags = CLONE_VM | CLONE_FS | CLONE_FILES | CLONE_SIGHAND | SIGCHLD;

  pid_t pid = clone(thread_func, stack_top, flags, NULL);
  if (pid == -1) {
    perror("clone");
    return 1;
  }

  waitpid(pid, NULL, 0);

  free(stack);
  return 0;
}
