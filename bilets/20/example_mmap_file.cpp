#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <iostream>

int main() {
  int fd = open("file", O_RDWR);
  struct stat st = {};
  fstat(fd, &st);
  char *ptr =
      (char *)mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  ptr[0] = 'X';

  msync(ptr, st.st_size, MS_SYNC);
  close(fd);
  munmap(ptr, 1000);
  return 0;
}