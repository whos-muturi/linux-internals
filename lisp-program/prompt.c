#include "mpc.h"
#include <stdio.h>
/* Declare a buffer for user input of size[2048] */
static char input[2048];

int main(int argc, char **argv) {
  /*print the Version and Exit method*/
  puts("Lispy version 0.0.0.0.1");
  puts("Press ctrl+c to Exit\n");

  while (1) {
    fputs("lispy> ", stdout);

    fgets(input, 2048, stdin);

    printf("No you're a %s", input);
  }
  return 0;
}
