#include <pthread.h>
#include <stdio.h>

#define ITERATIONS 1000000

long counter = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *increment(void *arg) {
  (void)arg;

  for (long i = 0; i < ITERATIONS; i++) {
    pthread_mutex_lock(&lock);

    counter++;

    pthread_mutex_unlock(&lock);
  }

  return NULL;
}
int main(void) {
  pthread_t t1;
  pthread_t t2;

  pthread_create(&t1, NULL, increment, NULL);
  pthread_create(&t2, NULL, increment, NULL);

  pthread_join(t1, NULL);
  pthread_join(t2, NULL);

  printf("Expected: %d\n", ITERATIONS * 2);
  printf("Actual:  %ld\n", counter);

  pthread_mutex_destroy(&lock);

  return 0;
}
