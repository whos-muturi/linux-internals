#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  int socket[2];

  if (socketpair(AF_UNIX, SOCK_STREAM, 0, socket) == -1) {
    perror("socketpair");
    return 1;
  }

  pid_t pid = fork();

  if (pid == -1) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {

    close(socket[0]);

    const char message[] = "Hello from the child";
    write(socket[1], message, sizeof(message));

    close(socket[1]);
    _exit(0);
  }

  close(socket[1]);

  char buffer[128];
  ssize_t n = read(socket[0], buffer, sizeof(buffer));

  if (n > 0) {
    write(STDOUT_FILENO, buffer, n);
  } else if (n == -1) {
    perror("read");
  }

  close(socket[0]);
  waitpid(pid, NULL, 0);

  return 0;
}
