#include <unistd.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <string>

int main() {
  char buffer[1024];
  int input_size = read(0, buffer, 1024);
  if (input_size == -1) {
    auto errno_str = std::to_string(errno);
    write(2, errno_str.data(), strlen(errno_str.data()));
    return 1;
  }
  for (int written = 0; written < input_size;) {
    int res_write = write(1, buffer + written, input_size - written);
    if (res_write == -1) {
      auto errno_str = std::to_string(errno);
      write(2, errno_str.data(), strlen(errno_str.data()));
      return 1;
    }
    written += res_write;
  }
}