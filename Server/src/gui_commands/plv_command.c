/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** plv_command
*/

// TODO plv #n L\n 
#include "server.h"

static int malloc_str(player_t *player, int client_fd)
{
    int id = count_int(client_fd);
    int level = count_int(player->level);
    int spaces = 3;
    int caracteres = 3;
    int cmd_len = id + spaces + caracteres + level;
    return cmd_len;
}

static char *create_command(player_t *player, int client_fd)
{
    int len = malloc_str(player, client_fd);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "plv ");
    strcat(cmd, convert_int(client_fd));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->level));
    strcat(cmd, "\n");
    return cmd;
}

char *command_plv(game_t *game, int client_fd)
{
    char *cmd;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true)
            break;
    }
    cmd = create_command(tmp, client_fd);
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
