/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** handle_win_loose
*/

#include "server.h"

void handle_win_loose(server_t *info, game_t *game)
{
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->level == LEVEL_WIN) {
            game->is_won = true;
            command_seg(tmp->team, game);
        }
    }
}
