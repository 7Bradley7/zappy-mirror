/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** forward
*/

#include "commands.h"

void forward(char **args, int *client_fd, game_t *game)
{
    int x = 0;
    int y = 0;
    (void)args;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->fd == (*client_fd))
            break;
    }
    y = tmp->coord.y;
    x = tmp->coord.x;
    if (tmp->orientation == NORTH) {
        if ((y - 1) >= 0)
            (tmp->coord.y--);
        else
            tmp->coord.y = (game->mp->rows - 1);
    }
    if (tmp->orientation == SOUTH) {
        if ((y + 1) < game->mp->rows)
            (tmp->coord.y++);
        else
            (tmp->coord.y = 0);
    }
    if (tmp->orientation == EAST) {
        if ((x + 1) < game->mp->cols)
            (tmp->coord.x++);
        else
            (tmp->coord.x = 0);
    }
    if (tmp->orientation == WEST) {
        if ((x - 1) >= 0)
            (tmp->coord.x--);
        else
            tmp->coord.x = (game->mp->cols - 1);
    }
    command_ppo(game, (*client_fd));
    (void)dprintf(tmp->fd, "ok\n");
}

void current(char **args, int *client_fd, game_t *game)
{
    (void)args;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->fd == (*client_fd)) {
            printf("ORR: %d\n", tmp->orientation);
            printf("X: %d\n", tmp->coord.x);
            printf("Y: %d\n", tmp->coord.y);
            printf("is_dead: %d\n", tmp->status);
            break;
        }
    }
}
