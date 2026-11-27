/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** time_set
*/

#include "server.h"

void handle_time(game_t **game)
{
    int elapsed = 0;

    clock_gettime(CLOCK_REALTIME, &((*game))->time->current_time);
    elapsed = (*game)->time->current_time.tv_sec - (*game)->time->start_time.tv_sec;

    // * HANDLE EVERY 20 SEC RESOURCES
    if (elapsed >= 20) {
        for (int i = 0; i < (*game)->mp->rows; i++)
            for (int j = 0; j < (*game)->mp->cols; j++)
                INIT_RESOURCES((*game)->mp);
        // display_array_map((*game)->mp->map, (*game)->mp->cols, (*game)->mp->rows);
        distribute_resources((*game)->mp->map, (*game)->mp);
        (*game)->time->start_time = (*game)->time->current_time;
        // printf("Countdown: seconds remaining =======================\n");
    }

  
    // printf("PRINT TIME\n");
    (*game)->time->timeout.tv_sec = 0;
    (*game)->time->timeout.tv_nsec = 100000000;
}
