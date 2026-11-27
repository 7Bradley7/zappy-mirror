/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** pbc_command
*/

// TODO pbc #n M\n
#include "server.h"

static int malloc_str(player_t *player, char *message, int client_fd)
{
    int id = count_int(client_fd);
    int msg_len = strlen(message);
    int spaces = 3;
    int caracteres = 3;
    int cmd_len = id + spaces + caracteres + msg_len;
    return cmd_len;
}

static char *create_command(player_t *player, char *message, int client_fd)
{
    int len = malloc_str(player, message, client_fd);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "pbc ");
    strcat(cmd, convert_int(client_fd));
    strcat(cmd, " ");
    strcat(cmd, message);
    strcat(cmd, "\n");
    return cmd;
}

char *command_pbc(game_t *game, int client_fd, char *message)
{
    char *cmd;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->is_gui == true)
            break;
    cmd = create_command(tmp, message, (client_fd));
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}

