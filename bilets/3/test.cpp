#include <iostream>

extern int a;

int main() { std::cout << a << '\n'; }

//-lawesome -L. -Wl,-rpath,.
// LD_LIBRARY_PATH