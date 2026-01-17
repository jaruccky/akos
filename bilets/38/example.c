#include <iostream>

int main() {
  int a = 5;
  int b = 7;

  // арифметика (обычно add/sub/imul/idiv)
  int s = a + b;  // add
  int d = a - b;  // sub
  int m = a * 3;  // imul
  int q = a / 2;  // idiv (или сдвиг, но чаще увидишь деление)

  // логика (and/or/xor)
  int an = a & b;   // and
  int orr = a | b;  // or
  int xr = a ^ b;   // xor

  // сдвиги (shl/shr) — тоже логические/битовые
  int shl = a << 2;  // shl
  int shr = a >> 1;  // sar/shr (для signed чаще sar)

  return 0;
}
