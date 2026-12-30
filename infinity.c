// SPDX-FileCopyrightText: 2026 Max van Massey
//
// SPDX-License-Identifier: Apache-2.0

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <math.h>

volatile sig_atomic_t keep_running = 1;

void handle_sigint(int sig) {
    (void)sig;
    keep_running = 0;
}

int main(void) {
    signal(SIGINT, handle_sigint);
    double t = 0.0;
    const char *text = "Beware of bugs in the above code; I have only proved it correct, not tried it.   ";

    printf("\033[?25l");

    while (keep_running) {
        for (int i = 0; text[i] != '\0'; i++) {
            double phase = t + (i * 0.15);
            int r = (int)((sin(phase) + 1.0) * 127.5);
            int g = (int)((sin(phase + 2.0) + 1.0) * 127.5);
            int b = (int)((sin(phase + 4.0) + 1.0) * 127.5);

            printf("\033[1;38;2;%d;%d;%dm%c", r, g, b, text[i]);
        }

        fflush(stdout);
        t += 0.25;
        usleep(15000);
    }

    printf("\033[?25h\033[0m\nCode proven correct! Exiting cleanly.\n");
    return 0;
}
