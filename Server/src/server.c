/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** server
*/

#include "server.h"
#include "zappy.h"
#include "messages.h"

static bool set_fds(server_t *info)
{
    FD_ZERO(&info->rfds);
    FD_SET(info->socket_desc, &info->rfds);
    FD_ZERO(&info->wfds);
    FD_SET(STDIN_FILENO, &info->rfds);
    for (int i = 0; i < MAX_FDS; i++) {                 // start with 1 bc the 0 is for GUI
        if (info->used_fds[i] > 0)
            FD_SET(info->used_fds[i], &info->rfds); // Add valid file descriptors to the read set
        if (info->used_fds[i] > info->max_fd)
            info->max_fd = info->used_fds[i];       // used by the select to know until what max_fd read
    }
    return true;
}

static void init_addr(struct sockaddr_in *serv_addr, int port)
{
    serv_addr->sin_family = AF_INET;
    serv_addr->sin_port = htons(port);
    // serv_addr->sin_addr.s_addr = INADDR_ANY;
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr->sin_addr) <= 0) {
        perror("inet_pton error");
    }
}

static bool init_server_connection(server_t *info, int port)
{
    int opt = 1;

    info->socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (info->socket_desc == -1)
        return false;
    if (setsockopt(info->socket_desc,
    SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)) < 0)
        return false;
    init_addr(&info->serv_addr, port);
    if (bind(info->socket_desc, (struct sockaddr *)&info->serv_addr,
    sizeof(info->serv_addr)) == -1)
        return false;
    if (listen(info->socket_desc, MAX_FDS) == -1)
        return false;
    return true;
}

static bool init_server(server_t *info, game_t **game, char **params)
{
    char port[12];

    (*game) = malloc(sizeof(game_t));
    (*game)->mp = malloc(sizeof(map_infos_t));
    (*game)->teams = NULL;
    check_params(params, (*game));
    if (!init_server_connection(info, (*game)->port)) {
        printf("haha\n");
        return false;
    }
    for (int i = 0; i < MAX_FDS; i++)
        info->used_fds[i] = 0;
    info->max_fd = info->socket_desc;
    if ((*game) == NULL)
        exit (1);
    (*game)->player = NULL;
    
    // * setup time
    (*game)->time = malloc(sizeof(time_game_t));
    map_setup((*game));
    sprintf(port, "%d", (*game)->port);
    MESS_SERVER_INIT_SUCCESS(port);
    return true;
}

static void handle_signals(int sig)
{
    if (sig == SIGINT) {
    }
}

static bool catch_signals(struct sigaction *sa, sigset_t *sigset)
{
    sa->sa_handler = handle_signals;
    sigemptyset(&sa->sa_mask);
    sa->sa_flags = 0;
    if (sigaction(SIGINT, sa, NULL) == -1)
        return false;
    if (sigemptyset(sigset) == -1)
        return false;
    return true;
}

int run_server(char **params)
{
    struct sigaction sa;
    sigset_t sigset;
    server_t info;
    game_t *game;

    if (!init_server(&info, &game, params) || !catch_signals(&sa, &sigset))
        return ERROR;
    clock_gettime(CLOCK_REALTIME, &(game)->time->start_time);
    while (1) {
        if (game->is_won == true)
            continue;
        set_fds(&info);
        handle_time(&game);
        pselect(info.max_fd + 1, &info.rfds, &info.wfds,
        NULL, &(game)->time->timeout, &sigset);
        if (pselect(info.max_fd + 1, &info.rfds, &info.wfds,
        NULL, &(game)->time->timeout, &sigset) < 0) {
            close(info.socket_desc);
            break;
        }
        handle_events(&info, &game);
    }
    return SUCCESS;
}
