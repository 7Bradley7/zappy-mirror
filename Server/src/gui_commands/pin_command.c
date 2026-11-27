/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** pin_command
*/

#include "server.h"

// TODO pin #n X Y q0 q1 q2 q3 q4 q5 q6\n

static int malloc_str(player_t *player, int client_fd)
{
    int id = count_int(client_fd);
    int pos_x = count_int(player->coord.x);
    int pos_y = count_int(player->coord.y);
    int res0 = count_int(player->inventory.food);
    int res1 = count_int(player->inventory.linemate);
    int res2 = count_int(player->inventory.mendiane);
    int res3 = count_int(player->inventory.sibur);
    int res4 = count_int(player->inventory.thystame);
    int res5 = count_int(player->inventory.phiras);
    int res6 = count_int(player->inventory.deraumere);
    int res_caracteres = res0 + res1 + res2 + res3 + res4 + res5 + res6;
    int caracteres = 3;
    int spaces = 11;
    int cmd_len = res_caracteres + spaces + caracteres + pos_x + pos_y + id;
    return (cmd_len);
}

static void init_command(player_t *player, char **cmd, int client_fd)
{
    strcat(*cmd, convert_int(client_fd));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->coord.x));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->coord.y));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->inventory.food));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->inventory.linemate));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->inventory.deraumere));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->inventory.sibur));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->inventory.mendiane));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->inventory.phiras));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(player->inventory.thystame));
}

char *command_pin(game_t *game, int client_fd)
{
    char *cmd;
    int len = 0;
    player_t *tmp = game->player;
    player_t *tmp_player = game->player;

    for(; tmp_player != NULL; tmp_player = tmp_player->next)
        if (tmp_player->fd == client_fd)
            break;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true)
            break;
    }
    len = malloc_str(tmp_player, client_fd);
    cmd = malloc(sizeof(char) * (len + 1));
    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "pin ");
    init_command(tmp_player, &cmd, client_fd);
    strcat(cmd, "\n");
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
