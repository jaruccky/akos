#include <unistd.h>

#include <cstdio>
int main() {
  int pid = fork();
  if (pid != 0) {
    getchar();
  }
}