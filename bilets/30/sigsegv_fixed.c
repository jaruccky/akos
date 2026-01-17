#include <signal.h>
#include <sys/mman.h>

#include <cstdio>

int* ptr = nullptr;

void handler(int num) {
  printf("I won't die\n");
  mprotect(ptr, 1000, PROT_READ | PROT_WRITE);
}

int main() {
  signal(SIGSEGV, &handler);

  ptr = (int*)mmap(0, 1000, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, 0, 0);
  *ptr = 5;  // SEGV, права только на чтение

  return 0;
}