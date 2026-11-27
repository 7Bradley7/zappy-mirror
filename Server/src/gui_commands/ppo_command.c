/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** ppo_command
*/

// TODO ppo #n X Y O\n ppo #n\n player’s position

#include "server.h"

static int malloc_str(player_t *player, int client_fd)
{
    int id = count_int(client_fd);
    int pos_x = count_int(player->coord.x);
    int pos_y = count_int(player->coord.y);
    int orientation = player->orientation;
    int spaces = 5;
    int caracteres = 3;
    int cmd_len = id + pos_x + pos_y + orientation + spaces + caracteres;
    return cmd_len;
}

static char *create_command(player_t *player, int client_fd)
{
    int len = malloc_str(player, client_fd);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "ppo ");
    strcat(cmd, convert_int(client_fd));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->coord.x));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->coord.y));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->orientation));
    strcat(cmd, "\n");
    return cmd;
}

char *command_ppo(game_t *game, int client_fd)
{
    player_t *tmp = game->player;
    char *cmd;
    player_t *tmp_player = game->player;

    for(; tmp_player != NULL; tmp_player = tmp_player->next)
        if (tmp_player->fd == client_fd)
            break;
    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true)
            break;
    }
    cmd = create_command(tmp_player, client_fd);
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
