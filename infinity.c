#include <stdio.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t keep_running = 1;

void handle_sigint(int sig) {
    (void)sig;
    keep_running = 0;
}

int main(void) {
    signal(SIGINT, handle_sigint);
    unsigned long i = 1;

    while (keep_running) {
        printf("[%lu] To infinity and beyond!!!!\n", i++);
        sleep(1);
    }

    printf("\nReached beyond! Exiting cleanly.\n");
    return 0;
}
