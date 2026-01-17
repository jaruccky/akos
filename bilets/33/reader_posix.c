#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#define SHM_NAME "/demo_shm"
#define SHM_SIZE 4096

typedef struct {
  int ready;
  char msg[256];
} shm_data_t;

int main() {
  int fd = shm_open(SHM_NAME, O_RDWR, 0666);
  if (fd == -1) {
    perror("shm_open");
    return 1;
  }

  shm_data_t *data =
      mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (data == MAP_FAILED) {
    perror("mmap");
    return 1;
  }

  while (data->ready == 0) usleep(1000);

  printf("reader_posix: got: %s\n", data->msg);

  munmap(data, SHM_SIZE);
  close(fd);

  shm_unlink(SHM_NAME);  // удаляем shm-объект
  return 0;
}
