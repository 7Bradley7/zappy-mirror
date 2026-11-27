/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** eject
*/

#include "server.h"

static void who_ejected(player_t *player_ejected)
{
    if (player_ejected->orientation == NORTH)
        player_ejected->coord.y--;
    if (player_ejected->orientation == EAST)
        player_ejected->coord.x++;
    if (player_ejected->orientation == SOUTH)
        player_ejected->coord.y++;
    if (player_ejected->orientation == WEST)
        player_ejected->coord.x--;
}

void eject(char **args, int *client_fd, game_t *game)
{
    player_t *current_player = game->player;
    player_t *all_client = game->player;

    (void)args;
    for(; current_player != NULL; current_player = current_player->next)
        if (current_player->fd == (*client_fd))
            break;
    for(; all_client != NULL; all_client = all_client->next) {
        (all_client->fd != current_player->fd) &&
        (all_client->coord.x == current_player->coord.x) &&
        (all_client->coord.y == current_player->coord.y) ?
        who_ejected(all_client) : 0;
    }
    command_pex(game, (*client_fd));
}
