/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** enw_command
*/

//TODO enw #e #n X Y\n

#include "server.h"

#define EGG_NB 1

static int malloc_str(game_t *game)
{
    int egg_id = count_int(EGG_NB);
    int id = count_int(game->player->id);
    int pos_x = count_int(game->player->coord.x);
    int pos_y = count_int(game->player->coord.y);
    int spaces = 5;
    int caracteres = 3;
    int cmd_len = id + pos_x + pos_y + spaces + caracteres + egg_id;
    return cmd_len;
}

static char *create_command(game_t *game)
{
    int len = malloc_str(game);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "enw ");
    strcat(cmd, convert_int(EGG_NB));
    strcat(cmd, " ");
    strcat(cmd, convert_int(game->player->id));
    strcat(cmd, " ");
    strcat(cmd, convert_int(game->player->coord.x));
    strcat(cmd, " ");
    strcat(cmd, convert_int(game->player->coord.y));
    strcat(cmd, "\n");
    return cmd;
}

char *command_enw(game_t *game, int client_fd)
{
    char *cmd;
    player_t *tmp = game->player;
    player_t *tmp_player = game->player;

    for(; tmp_player != NULL; tmp_player = tmp_player->next)
        if (tmp_player->fd == client_fd)
            break;

    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->is_gui == true)
            break;
    cmd = create_command(game);
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
