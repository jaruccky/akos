#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

//ipcs -p

#define FTOK_PATH "/tmp"
#define FTOK_PROJ_ID 'A'
#define SHM_SIZE 4096

typedef struct {
  int ready;
  char msg[256];
} shm_data_t;

int main() {
  key_t key = ftok(FTOK_PATH, FTOK_PROJ_ID);
  if (key == -1) {
    perror("ftok");
    return 1;
  }

  int shmid = shmget(key, SHM_SIZE, 0666);
  if (shmid == -1) {
    perror("shmget");
    return 1;
  }

  shm_data_t *data = (shm_data_t *)shmat(shmid, NULL, 0);
  if (data == (void *)-1) {
    perror("shmat");
    return 1;
  }

  while (data->ready == 0) sleep(1);

  printf("reader_sysv_ftok: got: %s\n", data->msg);

  if (shmdt(data) == -1) {
    perror("shmdt");
    return 1;
  }

  // удаляем сегмент
  if (shmctl(shmid, IPC_RMID, NULL) == -1) {
    perror("shmctl(IPC_RMID)");
    return 1;
  }

  return 0;
}
