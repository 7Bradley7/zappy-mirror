/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** connect_nbr
*/

#include "server.h"

void connect_nbr(char **args, int *client_fd, game_t *game)
{
    printf("here\n");
    (void)args;
    player_t *tmp_player = game->player;
    teams_t *teams = game->teams;

    for(; tmp_player != NULL; tmp_player = tmp_player->next)
        if (tmp_player->fd == (*client_fd))
            break;
    for(; teams != NULL; teams = teams->next)
        if (strcmp(teams->name, tmp_player->team) == 0)
            break;
    (void)dprintf(tmp_player->fd, "%d\n", teams->nbr_slot_avalaible);
}
