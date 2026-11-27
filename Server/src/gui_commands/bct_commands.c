/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** bct_commands
*/

#include "server.h"

static int malloc_str(map_t **map, int i, int j)
{
    int i_size = count_int(i);
    int j_size = count_int(j);
    int res0 = count_int(map[i][j].res->food);
    int res1 = count_int(map[i][j].res->linemate);
    int res2 = count_int(map[i][j].res->mendiane);
    int res3 = count_int(map[i][j].res->sibur);
    int res4 = count_int(map[i][j].res->thystame);
    int res5 = count_int(map[i][j].res->phiras);
    int res6 = count_int(map[i][j].res->deraumere);
    int ressources_caractere = res0 + res1 + res2 + res3 + res4 + res5 + res6;
    int spaces = 13;
    int cmd_len = ressources_caractere + spaces + i_size + j_size;
    return (cmd_len);
}

static void init_command(char **cmd, map_t **map, int i, int j)
{
    strcpy(*cmd, "bct ");
    strcat(*cmd, convert_int(i));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(j));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(map[i][j].res->food));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(map[i][j].res->linemate));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(map[i][j].res->deraumere));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(map[i][j].res->sibur));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(map[i][j].res->mendiane));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(map[i][j].res->phiras));
    strcat(*cmd, " ");
    strcat(*cmd, convert_int(map[i][j].res->thystame));
    strcat(*cmd, "\n");
}

static char *create_command(map_t **map, int i, int j)
{
    int len = malloc_str(map, i, j);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    init_command(&cmd, map, i, j);
    return cmd;
}

char *command_bct(game_t *game)
{
    int len = 0;
    char *temp;
    char *cmd;

    for (int i = 0; i != game->mp->cols; i += 1) {
        for (int j = 0; j != game->mp->rows; j += 1) {
            temp = create_command(game->mp->map, i, j);
            len += strlen(temp);
            free(temp);
        }
    }
    cmd = malloc(sizeof(char) * (len + 1));
    if (!cmd) {
        return NULL;
    }
    cmd[0] = '\0';
    for (int i = 0; i != game->mp->cols; i += 1) {
        for (int j = 0; j != game->mp->rows; j += 1) {
            temp = create_command(game->mp->map, i, j);
            strcat(cmd, temp);
            free(temp);
        }
    }
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui ==  true)
            break;
    }
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
