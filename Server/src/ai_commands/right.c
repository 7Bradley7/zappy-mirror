/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** right
*/

#include "commands.h"

void right(char **args, int *client_fd, game_t *game)
{
    (void)args;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->fd == (*client_fd))
            break;
    if (tmp->orientation < 3)
        tmp->orientation++;
    else
        tmp->orientation = 0;
    // command_ppo(game, client_fd);
    printf("RIGHT IS FINISHED\n");
    command_ppo(game, (*client_fd));
    (void)dprintf(tmp->fd, "ok\n");
}
