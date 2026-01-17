#include <signal.h>

#include <cstdio>

int x = 0;

void handler_fpe(int num) { printf("I won't die FPE\n"); }

void handler(int num) {
  printf("I won't die SEGV\n");
  num / x;
}

int* p = nullptr;

int main() {
  signal(SIGFPE, &handler_fpe);
  signal(SIGSEGV, &handler);

  *p = 1;

  return 0;
}