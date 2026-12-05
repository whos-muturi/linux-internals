#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
  pid_t result;

  printf("Before fork()\n");

  result = fork();

  if (result < 0) {
    perror("fork");
    return 1;
  }

  if (result == 0) {
    printf("I am the child process.\n");
    printf("My PID: %d\n", getpid());
    printf("My parent PID: %d\n", getppid());
  } else {
    printf("I am the parent process.\n");
    printf("My PID: %d\n", getpid());
    printf("My child PID: %d\n", result);
  }

  return 0;
}
