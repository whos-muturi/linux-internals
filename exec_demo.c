#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
  pid_t result = fork();

  if (result < 0) {
    perror("fork");
    return 1;
  }

  if (result == 0) {
    printf("Child: about to execute ls\n");
    fflush(stdout);

    char *args[] = {"ls", "-l", NULL};

    execvp("ls", args);
    _exit(127);
  }

  printf("Parent: created child with PID %d\n", result);

  return 0;
}
