#include <stdio.h>
#include <stdlib.h>

int main(void) {
  int *numbers = malloc(5 * sizeof(int));

  if (numbers == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    return 1;
  }
  for (int i = 0; i < 5; i++) {
    numbers[i] = (i + 1) * 10;
  }

  for (int i = 0; i < 5; i++) {
    printf("numbers[%d] = %d\n", i, numbers[i]);
  }

  free(numbers);

  return 0;
}
