/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** commands
*/

#ifndef COMMANDS_H_
    #define COMMANDS_H_
    #include "server.h"

    #define NEW_INPUT ((FD_ISSET(info->used_fds[i], &info->rfds) && \
    info->used_fds[i] > 0))

typedef struct handle_commands_s {
    const char *all_cmd;
    void (*const cmd)(char **, int *, game_t *);
    int time_limit;
} handle_command_t;

void forward(char **args, int *client_fd, game_t *game);
void right(char **args, int *client_fd, game_t *game);
void left(char **args, int *client_fd, game_t *game);
void inventory(char **args, int *client_fd, game_t *game);
void look(char **args, int *client_fd, game_t *game);
void broadcast(char **args, int *client_fd, game_t *game);
void current(char **args, int *client_fd, game_t *game);
void connect_nbr(char **args, int *client_fd, game_t *game);
void eject(char **args, int *client_fd, game_t *game);
void incantation(char **args, int *client_fd, game_t *game);
void fork_player(char **args, int *client_fd, game_t *game);
void take_objects(char **args, int *client_fd, game_t *game);
void set_objects_down(char **args, int *client_fd, game_t *game);

static const handle_command_t ALL_CMD[] = {
    { "Forward", forward, 7 },
    { "Right", right, 500 },
    { "Left", left, 1000},
    { "Inventory", inventory, 1 },
    { "Look", look, 7 },
    { "Broadcast", broadcast, 7 },
    { "Fork", fork_player, 42 },
    { "Connect_nbr", connect_nbr, 1 },
    { "Eject", eject, 7},
    { "Incantation", incantation, 300 },
    { "C", current, 0},
    {"Take", take_objects, 7},
    {"Set", set_objects_down, 7},
    // {"msz", command_msz, 0},
    // {"bct", command_bct, 0},
    // {"tna", command_tna, 0},
    // {"ppo", command_ppo, 0},
    // {"plv", command_plv, 0},
    // {"pin", command_pin, 0},
    { NULL, NULL, 0 }
};

#endif /* !COMMANDS_H_ */
