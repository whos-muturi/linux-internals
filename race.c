#include <pthread.h>
#include <stdio.h>

#define ITERATIONS 1000000

long counter = 0;

void *increment(void *arg) {
  (void)arg;

  for (long i = 0; i < ITERATIONS; i++) {

    counter++;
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
  printf("Actual: %ld\n", counter);

  return 0;
}
