#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *worker(void *arg) {
  int id = *(int *)arg;

  for (int i = 1; i <= 5; i++) {
    printf("Thread %d: iteration %d\n", id, i);
    sleep(1);
  }

  return NULL;
}

int main(void) {
  pthread_t thread1;
  pthread_t thread2;

  int id1 = 1;
  int id2 = 2;

  pthread_create(&thread1, NULL, worker, &id1);
  pthread_create(&thread2, NULL, worker, &id2);

  pthread_join(thread1, NULL);
  pthread_join(thread2, NULL);

  printf("Both threads have finished.\n");

  return 0;
}
