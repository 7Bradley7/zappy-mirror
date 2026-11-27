/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** seg_command
*/

#include "server.h"
// TODO seg N\n

static int malloc_str(char *winner_team)
{
    int team_name_len = strlen(winner_team);
    int spaces = 2;
    int caracteres = 3;
    int cmd_len = team_name_len + spaces + caracteres;
    return cmd_len;
}

static char *create_command(char *winner_team)
{
    int len = malloc_str(winner_team);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "seg ");
    strcat(cmd, winner_team);
    strcat(cmd, "\n");
    return cmd;
}

char *command_seg(char *winner_team, game_t *game)
{
    char *cmd = create_command(winner_team);
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui ==  true)
            break;
    }
    write(tmp->fd_gui, cmd, strlen(cmd));
    return cmd;
}
