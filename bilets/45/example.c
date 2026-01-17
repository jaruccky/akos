#include <stdint.h>
#include <stdio.h>
#include <time.h>

static inline uint64_t ns() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ull + ts.tv_nsec;
}

uint64_t chain1(int N) {
  volatile uint64_t x = 0;
  for (int i = 0; i < N; i++) x++;
  return x;
}

uint64_t chain2(int N) {
  volatile uint64_t x = 0, y = 0;
  for (int i = 0; i < N; i++) {
    x++;
    y++;
  }
  return x + y;
}

int main() {
  int N = 400000000;  // можно уменьшить, если долго

  uint64_t t1 = ns();
  uint64_t r1 = chain1(N);
  uint64_t t2 = ns();

  uint64_t t3 = ns();
  uint64_t r2 = chain2(N);
  uint64_t t4 = ns();

  double s1 = (t2 - t1) / 1e9;
  double s2 = (t4 - t3) / 1e9;

  printf("chain1: %.6f s (res=%llu)\n", s1, (unsigned long long)r1);
  printf("chain2: %.6f s (res=%llu)\n", s2, (unsigned long long)r2);
}
