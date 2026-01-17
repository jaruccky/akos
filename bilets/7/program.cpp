#include <stdio.h>
#include <stdlib.h>

int sum(int a, int b) {
  int result = a + b;
  return result;
}

int divide(int a, int b) { return a / b; }

void crash() {
  int *p = NULL;
  *p = 123;
}

int main() {
  int x = 10;
  int y = 5;

  int s = sum(x, y);
  printf("sum = %d\n", s);

  int div = divide(x, 1);
  printf("div = %d\n", div);

  crash();

  return 0;
}

// sudo sysctl -w kernel.core_pattern=core.%p
// cat /proc/sys/kernel/core_pattern
// gdb -c core ./a.out