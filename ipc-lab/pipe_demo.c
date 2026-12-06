#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  int fds[2];

  // Create the pipe
  if (pipe(fds) == -1) {
    perror("pipe");
    return 1;
  }

  // Create a child process
  pid_t pid = fork();

  if (pid == -1) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    // CHILD PROCESS

    close(fds[0]); // Child doesn't read

    const char message[] = "Hello from the child process!";

    write(fds[1], message, sizeof(message));

    close(fds[1]);
    _exit(0);
  }

  else {
    // PARENT PROCESS

    close(fds[1]); // Parent doesn't write

    char buffer[128];

    ssize_t bytes = read(fds[0], buffer, sizeof(buffer));

    if (bytes > 0) {
      write(STDOUT_FILENO, buffer, bytes);
    }

    close(fds[0]);

    waitpid(pid, NULL, 0);
  }

  return 0;
}
