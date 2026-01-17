#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <unistd.h>

int main(void) {
  size_t alloc = 200ULL * 1024 * 1024;
  printf("Allocating %zu bytes...\n", alloc);

  void *p = mmap(NULL, alloc, PROT_READ | PROT_WRITE,
                 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

  if (p == MAP_FAILED) {
    fprintf(stderr, "mmap failed: %s\n", strerror(errno));
    return 1;
  }

  // ... можно использовать память ...

  if (munmap(p, alloc) != 0) {
    fprintf(stderr, "munmap failed: %s\n", strerror(errno));
    return 1;
  }

  return 0;
}
