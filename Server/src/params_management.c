/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** params_management
*/

#include "server.h"

static void get_port(game_t *game, char **params)
{
    int port = 0;

    for (int i = 0; params[i]; i++) {
        if ((strcmp(params[i], "-p") == 0) && params[i + 1] != NULL) {
            if (strlen(params[i + 1]) == 4)
                game->port = atoi(params[i + 1]);
        }
    }
    // if (port < 1024 || port > 65535)
    //     fprintf(stderr, "Invalid port number.\n");
    //game->port = port;
}

static void get_width(game_t *game, char **params)
{
    int width = 0;

    for (int i = 0; params[i]; i++) {
        if ((strcmp(params[i], "-x") == 0) && params[i + 1] != NULL)
            game->mp->rows = atoi(params[i + 1]);
    }
    // if (width < 1)
    //     fprintf(stderr, "Invalid world width.\n");
    //game->mp->rows = width;
}

static void get_height(game_t *game, char **params)
{
    int height = 0;

    for (int i = 0; params[i]; i++) {
        if ((strcmp(params[i], "-y") == 0) && params[i + 1] != NULL)
            game->mp->cols = atoi(params[i + 1]);
    }
    // if (height < 1)
    //     fprintf(stderr, "Invalid world height.\n");
    //game->mp->cols = height;
}

static void get_nb_clients(game_t *game, char **params)
{
    int nb_clients = 0;

    for (int i = 0; params[i]; i++) {
        if ((strcmp(params[i], "-c") == 0) && params[i + 1] != NULL)
            game->max_clients = atoi(params[i + 1]);
    }
    // if (nb_clients < 2)
    //     fprintf(stderr, "Invalid number of clients.\n");
    //game->max_clients = nb_clients;
}

static void get_freq(game_t *game, char **params)
{
    int freq = 0;

    for (int i = 0; params[i]; i++) {
        if ((strcmp(params[i], "-f") == 0) && params[i + 1] != NULL)
            game->freq = atoi(params[i + 1]);
    }
    // if (freq < 1)
    //     fprintf(stderr, "Invalid number of freq.\n");
//    game->freq = freq;
}

static void get_teams(game_t *game, char **params)
{
    char *teams[5] = {"Team1", "Team2", "Team3", "Team4"};
    bool found = false;

    for (int i = 0; params[i]; i++) {
        if ((strcmp(params[i], "-n") == 0) && params[i + 1] != NULL) {
            team_init(game, params);
            found = true;
            break;
        }
    }
    if (found == false) {
        team_init_default(game, teams);
    }
}

static void set_default_values(game_t *game)
{
    game->port = 4242;
    game->mp->rows = 10;
    game->mp->cols = 10;
    game->freq = 100; // *
    game->max_clients = 100;
}

int check_params(char **params, game_t *game)
{
    set_default_values(game);
    get_port(game, params);
    get_width(game, params);
    get_height(game, params);
    get_nb_clients(game, params);
    get_freq(game, params);
    get_teams(game, params);
    return 0;
}
