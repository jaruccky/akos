int func(int a, int b) {
  int c[100];
  c[0] = 1;
  return -1;
}

int main() {
  int d = 1;
  int e = d + func(1, 1);
}

// ...
// prev code
// ---
// address rbp + 8
// prev_rbp <- rbp
// ...
// last_value <-rsp
// ...