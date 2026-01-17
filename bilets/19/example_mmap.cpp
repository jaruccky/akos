#include <sys/mman.h>

#include <iostream>

int main() {
  getchar();

  // char* ptr = (char*)mmap(NULL, 1000, PROT_READ | PROT_WRITE,
  //                         MAP_PRIVATE | MAP_ANONYMOUS, 0, 0);
  char* ptr = (char*)mmap((void*)0x600000000000, 1000, PROT_READ | PROT_WRITE,
                          MAP_PRIVATE | MAP_ANONYMOUS, 0, 0);
  // ptr = mremap(ptr, 1000, 8192, MREMAP_MAYMOVE);
  std::cout << (void*)ptr << '\n';
  getchar();

  for (int i = 0; i < 1000; ++i) {
    *(ptr + i) = 'a';
  }

  munmap(ptr, 1000);
  return 0;
}