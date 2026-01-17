#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <iostream>

int main() {
  int fd = open("testcode", O_RDWR);
  struct stat st = {};
  fstat(fd, &st);
  char *ptr =
      (char *)mmap(NULL, st.st_size, PROT_READ | PROT_EXEC, MAP_PRIVATE, fd, 0);
  std::cout << ptr[0];
  int (*func)(int) = (int (*)(int))(ptr + 0x40);
  int number;
  std::cin >> number;
  std::cout << func(number) << '\n';

  close(fd);
  munmap(ptr, st.st_size);
  return 0;
}