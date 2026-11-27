/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** check_commands
*/

#include "server.h"

static bool command_with_args(int *client_fd, char **command, game_t *game)
{
    if (strcmp(command[0], "tna") == 0) {
        printf("here\n");
        command_tna(game);
        return true;
    }
    if (strcmp(command[0], "ppo") == 0) {
        command_ppo(game, (*client_fd));
        return true;
    }
    if (strcmp(command[0], "plv") == 0) {
        command_plv(game, (*client_fd));
        return true;
    }
    if (strcmp(command[0], "pin") == 0) {
        command_pin(game, (*client_fd));
        return true;
    }
    return false;
}

void process_command(int *client_fd, char **command, game_t *game)
{
    if (strcmp(command[0], "msz") == 0) {
        command_msz(game);
        return;
    }
    if (strcmp(command[0], "bct") == 0) {
        command_bct_tile(client_fd, game, atoi(command[1]), atoi(command[2]));
        return;
    }
    if (strcmp(command[0], "msz") == 0) {
        command_msz(game);
        return;
    }
    if (command_with_args(client_fd, command, game) == true)
        return;
    printf("Unknown command: %s\n", command[0]);
    return;
}
