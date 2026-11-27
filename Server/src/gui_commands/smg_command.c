/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** smg_command
*/

#include "server.h"
// TODO smg M\n

static int malloc_str(char *message)
{
    int msg_len = strlen(message);
    int spaces = 2;
    int caracteres = 3;
    int cmd_len = msg_len + spaces + caracteres;
    return cmd_len;
}

static char *create_command(char *message)
{
    int len = malloc_str(message);
    char *cmd = malloc(sizeof(char) * (len  + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    if (cmd == NULL)
        return NULL;
    strcpy(cmd, "smg ");
    strcat(cmd, message);
    strcat(cmd, "\n");
    return cmd;
}

char *command_smg(game_t *game, char *message)
{
    char *cmd = create_command(message);
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui ==  true)
            break;
    }
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
