/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** edi_command
*/

// TODO edi #e\n

#include "server.h"
#define EGG_NB 1

static int malloc_str(game_t *game)
{
    (void)game;
    int egg_id = count_int(EGG_NB);
    int spaces = 2;
    int caracteres = 3;
    int cmd_len = egg_id + spaces + caracteres;
    return cmd_len;
}

static char *create_command(game_t *game)
{
    int len = malloc_str(game);
    char *cmd = malloc(sizeof(char) * (len + 1));

    if (cmd == NULL)
        return NULL;
    cmd[len + 1] = '\0';
    strcpy(cmd, "edi ");
    strcat(cmd, convert_int(EGG_NB));
    strcat(cmd, "\n");
    return cmd;
}

char *command_edi(game_t *game)
{
    char *cmd;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->is_gui == true)
            break;
    cmd = create_command(game);
    write(tmp->fd_gui, cmd, strlen(cmd));

    return cmd;
}
