#include <stdio.h>
#include <unistd.h>

int main() {
  void *start = sbrk(0);  // текущая граница кучи
  printf("Start break: %p\n", start);

  getchar();
  void *mem = sbrk(100);  // увеличить кучу на 100 байт
  if (mem == (void *)-1) {
    perror("sbrk");
    return 1;
  }

  printf("Allocated 100 bytes at: %p\n", mem);
  printf("New break: %p\n", sbrk(0));

  getchar();
  // освобождение (двигаем break обратно)
  if (sbrk(-100) == (void *)-1) {
    perror("sbrk free");
    return 1;
  }

  printf("Break after free: %p\n", sbrk(0));
  getchar();
  return 0;
}