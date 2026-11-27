/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** handling_execution
*/

#include "server.h"
#include "commands.h"

static void management_life_time_unit(player_t *current_player, game_t *game)
{
    current_player->inventory.food--;
    if (current_player->inventory.food <= 0) {
        current_player->inventory.food = 0;
        // printf("ICI MORT 1\n");

        if (current_player->status == ALIVE) {
            printf("ICI MORT\n");
            current_player->status = DEAD;
            // printf("PLAYER FD _>_>_>_>__>_>__>_ : %d\n", current_player->fd);
            command_pdi(game, current_player->fd);
        }
    }
}

void handling_commands_execution(game_t *game, char **args)
{
    player_t *tmp = game->player;

    int time = 0;
    int elapsed_player = 0;
    int elapsed_cmd = 0;

    for(int i = 0; tmp != NULL; tmp = tmp->next, i++) {
        queue_t *queue_tmp = tmp->queue;

        // ! recuérer le time actuel
        clock_gettime(CLOCK_REALTIME, &(tmp)->current_time);
        // ! get le temps elapsé
        elapsed_player = tmp->current_time.tv_sec - tmp->start_time.tv_sec;

        // * HANDLE PLYER TIME LIFE
        // if (elapsed_player >= (TIME_UNIT_LIFE / game->freq)) 
        if (elapsed_player >= 5 && tmp->is_connected == true) {
            printf("see graphic \n");
            tmp->start_time = tmp->current_time;
            management_life_time_unit(tmp, game);
        }

        // ! check if queue is NULL
        if (queue_tmp == NULL)
            continue;
        clock_gettime(CLOCK_REALTIME, &(queue_tmp)->current_time_queue);
        elapsed_cmd = queue_tmp->current_time_queue.tv_sec - queue_tmp->start_time_queue.tv_sec;
        printf("%d\n", elapsed_cmd);


        // * =========== QUEUE ============= *

        // ! check si le premier element de la queue n'est pas vide.
        if (queue_tmp->cmd[0] != 0) {
            for (size_t i = 0; ALL_CMD[i].all_cmd; i++) {
                // ! check si le premier element de la queue correspond à une cmd.
                if (strcmp(ALL_CMD[i].all_cmd, queue_tmp->cmd[0]) == 0) {
                    time = ALL_CMD[i].time_limit / game->freq;
                    if((elapsed_cmd == 0) && (queue_tmp->is_launch == false)) {
                        printf("CMDDD\n");
                        ALL_CMD[i].cmd(args, &(tmp)->fd, game);
                        write(tmp->fd, "ok", strlen("ok"));
                        queue_tmp->is_launch = true;
                    } else if (elapsed_cmd >= time) {
                        // ! Remove the command from que head of the queue
                         dequeue(&(tmp)->queue);
                         if (tmp->queue != NULL)
                            clock_gettime(CLOCK_REALTIME, &(tmp->queue->start_time_queue));
                    }
                }
            }
        }


        // // ! check si le premier element de la queue n'est pas vide.
        // if (queue_tmp->cmd[0] != 0) {
        //     for (size_t i = 0; ALL_CMD[i].all_cmd; i++) {
        //         // ! check si le premier element de la queue correspond à une cmd.
        //         if (strcmp(ALL_CMD[i].all_cmd, queue_tmp->cmd[0]) == 0) {
        //             time = ALL_CMD[i].time_limit / game->freq;
        //             if(elapsed_cmd >= time) {
        //                 ALL_CMD[i].cmd(args, &(tmp)->fd, game);
        //            //     clock_gettime(CLOCK_REALTIME, &(queue_tmp)->current_time_queue);
        //                // queue_tmp->start_time_queue = queue_tmp->current_time_queue;
        //                 // ! Remove the command from que head of the queue
        //                 dequeue(&(tmp)->queue);
        //                if (tmp->queue != NULL) {
        //                     clock_gettime(CLOCK_REALTIME, &(tmp->queue->start_time_queue));
        //                 }
        //             }
        //         }
        //     }
        // }
    }
}
