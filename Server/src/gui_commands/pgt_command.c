/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** pgt_command
*/

//TODO pgt #n i\n
#include "server.h"

static int malloc_str(player_t *player, int res_to_drop, int client_fd)
{
    int id = count_int(client_fd);
    int res_len = count_int(res_to_drop);
    int spaces = 3;
    int caracteres = 3;
    int cmd_len = id + spaces + caracteres + res_len;
    return cmd_len;
}

static char *create_command(player_t *player, int res_to_drop, int client_fd)
{
    int len = malloc_str(player, res_to_drop, client_fd);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "pgt ");
    strcat(cmd, convert_int(client_fd));
    strcat(cmd, " ");
    strcat(cmd, convert_int(res_to_drop));
    strcat(cmd, "\n");
    return cmd;
}

char *command_pgt(game_t *game, int client_fd, int res_to_drop)
{
    char *cmd;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true)
            break;
    }
    cmd = create_command(tmp, res_to_drop, client_fd);
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
