/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** tna_command
*/

// TODO tna N\n * nbr_teams tna\n
#include "server.h"

static int malloc_str(game_t *game)
{
    (void)game;
    int spaces = 0;
    int caracteres = 0;
    int cmd_len = 0;
    teams_t *tmp = game->teams;

    for(; tmp != NULL; tmp = tmp->next) {
        caracteres += strlen(tmp->name) + 3;
        spaces += 2;
    }
    cmd_len = spaces + caracteres;
    free(tmp);
    return cmd_len;
}

static char *create_command(game_t *game)
{
    int len = malloc_str(game);
    char *cmd = malloc(sizeof(char) * (len + 1));
    teams_t *tmp = game->teams;
    int i = 0;

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "tna ");
    for (; tmp != NULL; tmp = tmp->next) {
        if (i > 0) {
            strcat(cmd, "tna ");
        }
        strcat(cmd, tmp->name);
        strcat(cmd, "\n");
        i += 1;
    }

    return cmd;
}

char *command_tna(game_t *game)
{
    char *cmd = create_command(game);
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui ==  true)
            break;
    }
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
