// lscpu

#include <chrono>
#include <iostream>

#define SIZE (64 * 1024 * 1024)

int main() {
  int *arr = new int[SIZE];

  // чтобы arr не был "мусором" (иначе UB при *=)
  for (int i = 0; i < SIZE; i++) arr[i] = 1;

  // Loop 1 time
  auto start1 = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < SIZE; i++) arr[i] *= 3;
  auto end1 = std::chrono::high_resolution_clock::now();

  // Loop 2 time
  auto start2 = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < SIZE; i += 16) arr[i] *= 3;
  auto end2 = std::chrono::high_resolution_clock::now();

  auto t1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1)
                .count();
  auto t2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2)
                .count();

  std::cout << "Loop 1: " << t1 << " ms\n";
  std::cout << "Loop 2: " << t2 << " ms\n";

  delete[] arr;
  return 0;
}
