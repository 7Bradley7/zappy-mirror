/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** pic_command
*/

// TODO pic X Y L #n #n . . . \n
#include "server.h"

static int malloc_str(player_t *player, int *list_id, int nb_id)
{
    int pos_x = count_int(player->coord.x);
    int pos_y = count_int(player->coord.y);
    int level = count_int(player->level);
    int id = 0;
    int spaces = 5;
    int caracteres = 3;
    int cmd_len = 0;

    for (int i = 0; i != nb_id; i += 1) {
        id += count_int(list_id[i]);
        if (i != nb_id - 1) {
            spaces += 1;
        }
    }
    cmd_len = pos_x + pos_y + spaces + caracteres + level + id;
    return cmd_len;
}

static char *create_command(player_t *player, int *list_id, int nb_id)
{
    int len = malloc_str(player, list_id, nb_id);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "pic ");
    strcat(cmd, convert_int(player->coord.x));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->coord.y));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->level));
    strcat(cmd, " ");
    for (int i = 0; i != nb_id; i += 1) {
        strcat(cmd, convert_int(list_id[i]));
        if (i == nb_id - 1) {
            strcat(cmd, "\n");
            break;
        }
        strcat(cmd, " ");
    }
    return cmd;
}

char *command_pic(game_t *game, int *client_fd, int *list_id, int nb_id)
{
    char *cmd;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true)
            break;
    }
    cmd = create_command(tmp, list_id, nb_id);
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
