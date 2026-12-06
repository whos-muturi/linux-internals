#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
  int fd = open("notes.txt", O_RDONLY);

  if (fd == -1) {
    perror("open");
    return 1;
  }

  char buffer[128];

  ssize_t bytes;

  while ((bytes = read(fd, buffer, sizeof(buffer))) > 0) {
    if (write(STDOUT_FILENO, buffer, bytes) == -1) {
      perror("write");
      close(fd);
      return 1;
    }
  }

  if (bytes == -1) {
    perror("read");
    close(fd);
    return 1;
  }

  close(fd);

  return 0;
}
