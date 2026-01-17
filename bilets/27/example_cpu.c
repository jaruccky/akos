#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>

static void print_cpu_limit(void) {
  struct rlimit rl;
  if (getrlimit(RLIMIT_CPU, &rl) != 0) {
    perror("getrlimit(RLIMIT_CPU)");
    return;
  }
  printf("CPU soft=%llu hard=%llu seconds\n", (unsigned long long)rl.rlim_cur,
         (unsigned long long)rl.rlim_max);
}

int main(void) {
  print_cpu_limit();

  struct rlimit rl;
  rl.rlim_cur = 1;  // soft
  rl.rlim_max = 2;  // hard
  if (setrlimit(RLIMIT_CPU, &rl) != 0) {
    fprintf(stderr, "setrlimit failed: %s\n", strerror(errno));
    return 1;
  }

  print_cpu_limit();

  while (1) {
  }
}
