#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>

static void burn_stack(int depth) {
  volatile char buf[1024 * 1024];
  buf[0] = (char)depth;
  if (depth > 0) burn_stack(depth - 1);
}

static void print_stack_limit(void) {
  struct rlimit rl;
  if (getrlimit(RLIMIT_STACK, &rl) != 0) {
    perror("getrlimit(RLIMIT_STACK)");
    return;
  }

  printf("STACK soft=%llu hard=%llu bytes\n", (unsigned long long)rl.rlim_cur,
         (unsigned long long)rl.rlim_max);
}

int main(void) {
  print_stack_limit();

  struct rlimit rl;
  if (getrlimit(RLIMIT_STACK, &rl) != 0) {
    perror("getrlimit");
    return 1;
  }

  const rlim_t want = 64ULL * 1024 * 1024;  // 64 MiB

  rl.rlim_cur = want;
  rl.rlim_max = want;
  if (setrlimit(RLIMIT_STACK, &rl) != 0) {
    fprintf(stderr, "setrlimit failed: %s\n", strerror(errno));
    return 3;
  }

  // rl.rlim_max = want + 1;
  // if (setrlimit(RLIMIT_STACK, &rl) != 0) {
  //   fprintf(stderr, "setrlimit failed: %s\n", strerror(errno));
  //   return 3;
  // }
  // rl.rlim_cur = 1;
  // if (setrlimit(RLIMIT_STACK, &rl) != 0) {
  //   fprintf(stderr, "setrlimit failed: %s\n", strerror(errno));
  //   return 3;
  // }
  print_stack_limit();
  burn_stack(10);
  return 0;
}
