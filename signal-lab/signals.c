#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

volatile sig_atomic_t running = 1;

void handle_sigint(int signal_number) {
  (void)signal_number;
  running = 0;
}

int main(void) {
  struct sigaction action = {0};
  action.sa_handler = handle_sigint;
  sigemptyset(&action.sa_mask);
  action.sa_flags = 0;

  if (sigaction(SIGINT, &action, NULL) == -1) {
    perror("sigaction");
    return 1;
  }

  printf("Programm running. Press ctrl+c to stop.\n");

  while (running) {
    printf("Still working...\n");
    sleep(1);
  }
  printf("\nSIGHT received. Cleaning up and exiting.\n");

  return 0;
}
