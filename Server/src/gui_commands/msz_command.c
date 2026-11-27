/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** msz_command
*/

#include "server.h"

static int malloc_str(game_t *game)
{
    int cols_len = count_int(game->mp->cols);
    int rows_len = count_int(game->mp->rows);
    int spaces = 3;
    int caracteres = 3;
    int cmd_len = cols_len + rows_len + spaces + caracteres;
    return cmd_len;
}

char *command_msz(game_t *game)
{
    int len = malloc_str(game);
    char *cmd = malloc(sizeof(char) * (len + 1));
    player_t *tmp = game->player;

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "msz ");
    strcat(cmd, convert_int(game->mp->cols));
    strcat(cmd, " ");
    strcat(cmd, convert_int(game->mp->rows));
    strcat(cmd, "\n");
    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui ==  true)
            break;
    }
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
