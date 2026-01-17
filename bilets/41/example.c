int add(int a, int b) {
  int c = a + b;
  return c;
}

int main() {
  int a = 5;
  int b = 7;
  int c = add(5, 7) + 1;
}


// ...
// other code
// ret adr <- rbp - 8
// prev rbp <- rbp
// ...
// last value <- rsp



// 1-й аргумент → RDI
// 2-й → RSI
// 3-й → RDX
// 4-й → RCX
// 5-й → R8
// 6-й → R9
// остальные → в стеке