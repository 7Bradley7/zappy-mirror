/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** inventory
*/

#include "commands.h"

void inventory(char **args, int *client_fd, game_t *game)
{
    (void)args;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->fd == (*client_fd))
            break;
    }
    dprintf(tmp->fd, "[linemate %d, deraumere %d, sibur %d, mendiane %d,"\
    "phiras %d, thystame %d, food %d]\n", tmp->inventory.linemate,
    tmp->inventory.deraumere, tmp->inventory.sibur, tmp->inventory.mendiane,
    tmp->inventory.phiras, tmp->inventory.thystame, tmp->inventory.food);
}
