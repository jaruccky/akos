#include <iostream>

int main() { std::cout << "hello world!" << '\n'; }

// hexdump -c
// objdump -t -d
// objcopy --strip-debug
// objcopy --dump-section