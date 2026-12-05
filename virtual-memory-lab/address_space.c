#include <stdio.h>
#include <stdlib.h>

int global_initialized = 42;
int global_uninitialized;

int main(void) {
  int local_variable = 100;

  int *heap_variable = malloc(sizeof(int));

  if (heap_variable == NULL) {
    perror("malloc");
    return 1;
  }

  *heap_variable = 200;

  printf("Initialized global:   %p\n", (void *)&global_initialized);

  printf("Uninitialized global: %p\n", (void *)&global_uninitialized);

  printf("Local variable:       %p\n", (void *)&local_variable);

  printf("Heap allocation:      %p\n", (void *)heap_variable);

  printf("Main function:        %p\n", (void *)main);

  free(heap_variable);

  return 0;
}
