#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, const char* argv[]) {
  int symbolic = 0;
  const char* name = NULL;
  const char* linkname = NULL;

  // ln <name> <linkname>
  if (argc == 3) {
    name = argv[1];
    linkname = argv[2];
  }
  // ln -s <name> <linkname>
  else if (argc == 4 && strcmp(argv[1], "-s") == 0) {
    symbolic = 1;
    name = argv[2];
    linkname = argv[3];
  } else {
    fprintf(stderr, "Usage: %s <name> <linkname> | %s -s <name> <linkname>\n",
            argv[0], argv[0]);
    return 1;
  }

  int res = symbolic ? symlink(name, linkname) : link(name, linkname);
  if (res == -1) {
    perror(symbolic ? "symlink" : "link");
    return 1;
  }

  return 0;
}
