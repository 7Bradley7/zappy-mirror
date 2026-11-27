/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** pie_command
*/

// TODO pie X Y R\n
#include "server.h"

#define INCENTATION_RESULT 8

static int malloc_str(player_t *player)
{
    int pos_x = count_int(player->coord.x);
    int pos_y = count_int(player->coord.y);
    int incent_res_len = count_int(INCENTATION_RESULT);
    int spaces = 4;
    int caracteres = 3;
    int cmd_len =  pos_x + pos_y + spaces + caracteres + incent_res_len;
    return cmd_len;
}

static char *create_command(player_t *player)
{
    int len = malloc_str(player);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "pie ");
    strcat(cmd, convert_int(player->coord.x));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->coord.y));
    strcat(cmd, " ");
    strcat(cmd, convert_int(INCENTATION_RESULT));
    strcat(cmd, "\n");
    return cmd;
}

char *command_pie(game_t *game, int *client_fd)
{
    char *cmd;
    player_t *tmp = game->player;
    player_t *tmp_player = game->player;

    for(; tmp_player != NULL; tmp_player = tmp_player->next)
        if (tmp_player->fd == client_fd)
            break;
    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true)
            break;
    }
    cmd = create_command(tmp_player);
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
