/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** *
*/

// TODO pnw #n X Y O L N

#include "server.h"

static int malloc_str(player_t *player, int client_fd)
{
    int id = count_int(client_fd);
    printf("over\n");
    int pos_x = count_int(player->coord.x);
    int pos_y = count_int(player->coord.y);
    int orientation = count_int(player->orientation);
    int level = count_int(player->level);
    printf("over1\n");
    int team_name_len = strlen(player->team);
    printf("over2\n");
    int spaces = 7;
    int caracteres = 3;
    int coor_len = pos_x + pos_y + orientation;
    int info_len = id + level + team_name_len;
    int cmd_len = coor_len + info_len + spaces + caracteres;
    return cmd_len;
}

static char *create_command(player_t *player, int client_fd)
{
        printf("before malloc\n");
    int len = malloc_str(player, client_fd);
    char *cmd = malloc(sizeof(char) * (len + 1));
    printf("after malloc\n");
    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    printf("afterzero\n");
    strcpy(cmd, "pnw ");
    strcat(cmd, convert_int(client_fd));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->coord.x));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->coord.y));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->orientation));
    strcat(cmd, " ");
    strcat(cmd, convert_int(player->level));
    strcat(cmd, " ");
    strcat(cmd, player->team);
    strcat(cmd, "\n");
    return cmd;
}

char *command_pnw(game_t *game, int client_fd)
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
            printf("HERE1\n");
    cmd = create_command(tmp_player, client_fd);
            printf("HERE2\n");
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
