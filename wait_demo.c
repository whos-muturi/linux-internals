#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  pid_t result = fork();

  if (result < 0) {
    perror("fork");
    return 1;
  }

  if (result == 0) {
    printf("Child: doing some work...\n");
    sleep(2);

    printf("Child: finished!\n");

    exit(42);
  }

  int status;
  printf("Parent: waiting for child...\n");

  if (waitpid(result, &status, 0) == -1) {
    perror("Waitpid");
    return 1;
  }

  if (WIFEXITED(status)) {
    printf("Parent: child exited with status %d\n", WEXITSTATUS(status));
  }

  return 0;
}
