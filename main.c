/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** main
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/select.h>

void countdown(int seconds) {
    struct timespec start;
    struct timespec current;
    clock_gettime(CLOCK_REALTIME, &start);

    while (1) {
        // Calculate elapsed time
        clock_gettime(CLOCK_REALTIME, &current);
        int elapsed = current.tv_sec - start.tv_sec;

        // Update countdown every second
        if (elapsed >= 3) {
            start = current;
            seconds -= 1;
            printf("Countdown: %d seconds remaining\n", seconds);
        }
        printf("test\n");
        // Use select for a non-blocking sleep
        struct timeval timeout;
        timeout.tv_sec = 0;
        timeout.tv_usec = 3000; // 100 milliseconds
        select(0, NULL, NULL, NULL, &timeout);

        // Here you can place other tasks you want to perform
    }
    printf("Countdown finished!\n");
}

int main() {
    int countdown_seconds = 10;

    countdown(countdown_seconds);

    return 0;
}


