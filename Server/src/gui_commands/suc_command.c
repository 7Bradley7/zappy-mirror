/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** suc_command
*/

// TODO suc\n
#include "server.h"

char *command_suc()
{
    char *cmd = malloc(sizeof(char) * (5));

    if (cmd == NULL)
        return NULL;
    cmd[5] = '\0';
    strcpy(cmd, "suc\n");
    return cmd;
}
