#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static inline uint64_t ns_now() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

static inline void touch(uint8_t *p, size_t bytes) {
  volatile uint8_t s = 0;
  for (size_t i = 0; i < bytes; i += 64) s += p[i];
  if (s == 123) printf("x");
}

static double measure_reads(uint8_t *p, size_t bytes, size_t iters) {
  volatile uint64_t sum = 0;

  uint64_t t0 = ns_now();
  for (size_t k = 0; k < iters; k++) {
    for (size_t i = 0; i < bytes; i += 64) {
      sum += p[i];
    }
  }
  uint64_t t1 = ns_now();

  double accesses = (double)(bytes / 64) * (double)iters;
  if (sum == 9999999) printf("!");
  return (double)(t1 - t0) / accesses;  // ns/access
}

int main() {
  const size_t L1 = 48 * 1024;
  const size_t L2 = 1280 * 1024;
  const size_t L3 = 12 * 1024 * 1024;

  const size_t blockL1 = 16 * 1024;        // <= L1
  const size_t blockL2 = 256 * 1024;       // <= L2
  const size_t blockL3 = 8 * 1024 * 1024;  // <= L3
  
  const size_t evictL1 = 2 * L1;
  const size_t evictL2 = 2 * L2;
  const size_t evictL3 = 2 * L3;

  uint8_t *aL1 = (uint8_t *)malloc(blockL1);
  uint8_t *aL2 = (uint8_t *)malloc(blockL2);
  uint8_t *aL3 = (uint8_t *)malloc(blockL3);
  uint8_t *aRAM = (uint8_t *)malloc(evictL3);

  if (!aL1 || !aL2 || !aL3 || !aRAM) {
    printf("malloc failed\n");
    return 1;
  }

  memset(aL1, 1, blockL1);
  memset(aL2, 2, blockL2);
  memset(aL3, 3, blockL3);
  memset(aRAM, 4, evictL3);

  printf("Assumed caches: L1=%zu KB, L2=%zu KB, L3=%zu KB\n", L1 / 1024,
         L2 / 1024, L3 / 1024);
  printf("Measured blocks: L1blk=%zu KB, L2blk=%zu KB, L3blk=%zu KB\n\n",
         blockL1 / 1024, blockL2 / 1024, blockL3 / 1024);

  const size_t iters = 2000;

  touch(aRAM, evictL3);
  touch(aL1, blockL1);
  double tL1 = measure_reads(aL1, blockL1, iters);

  touch(aRAM, evictL3);
  touch(aL2, blockL2);
  touch(aRAM, evictL1);
  double tL2 = measure_reads(aL2, blockL2, iters);

  touch(aRAM, evictL3);
  touch(aL3, blockL3);
  touch(aRAM, evictL2);
  double tL3 = measure_reads(aL3, blockL3, iters);

  touch(aRAM, evictL3);
  double tRAM = measure_reads(aRAM, evictL3, 50);

  printf("RESULTS (ns/access, step=64B):\n");
  printf("L1-hit : %.3f\n", tL1);
  printf("L2-hit : %.3f\n", tL2);
  printf("L3-hit : %.3f\n", tL3);
  printf("RAM    : %.3f\n", tRAM);

  free(aL1);
  free(aL2);
  free(aL3);
  free(aRAM);
  return 0;
}
