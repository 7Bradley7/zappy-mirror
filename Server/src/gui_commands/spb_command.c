/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** spb_command
*/

// TODO sbp\n
#include "server.h"

char *command_spb()
{
    char *cmd = malloc(sizeof(char) * (5));

    if (cmd == NULL)
        return NULL;
    cmd[5] = '\0';
    strcpy(cmd, "spb\n");
    return cmd;
}
