
int main() {
  int a;
  int b;
  int c = a + b;
  // exit(0);
}

// ld -o test test.o -lc /lib/x86_64-linux-gnu/libstdc++.so.6 -dynamic-linker
// /lib64/ld-linux-x86-64.so.2 /lib/x86_64-linux-gnu/libm.so.6
// /lib/x86_64-linux-gnu/libgcc_s.so.1 -e main