// #include <iostream>

// void swap_int(int *a, int *b) {
//   int x = *a;
//   int y = *b;

//   asm volatile("xchg %0, %1" : "+r"(x), "+r"(y) : : "cc");

//   *a = x;
//   *b = y;
// }

// int main() {
//   int a = 10;
//   int b = 5;
//   swap_int(&a, &b);
//   std::cout << a << b;
// }

// #include <stdint.h>

// #include <iostream>

// int main() {
//   uint64_t t0, t1;

//   asm volatile("rdtsc" : "=A"(t0));
//   long long x = 1;
//   for (int i = 0; i < 100; ++i) {
//     x *= 2;
//   }
//   asm volatile("rdtsc" : "=A"(t1));

//   uint64_t cycles = t1 - t0;
//   std::cout << cycles;
//   return 0;
// }

// static inline uint64_t select_cmov(uint64_t a, uint64_t b, uint64_t bit) {
//   uint64_t out;
//   // out = b; if (bit != 0) out = a;
//   asm volatile(
//       "mov %2, %0\n\t"
//       "test %3, %3\n\t"
//       "cmovne %1, %0\n\t"
//       : "=&r"(out)
//       : "r"(a), "r"(b), "r"(bit)
//       : "cc");
//   return out;
// }
