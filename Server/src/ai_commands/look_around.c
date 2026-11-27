/*
** EPITECH PROJECT, 2023
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** look_around.c
*/

#include "commands.h"

int get_vision_range(int level) {
    switch(level) {
        case 1: return 3;
        case 2: return 5;
        case 3: return 7;
        case 4: return 9;
        case 5: return 11;
        case 6: return 13;
        case 7: return 15;
        case 8: return 17;
        default: return 0;
    }
}

static void get_result_on_tile(resources_t *res, char *result, int *found)
{
    res->food > 0 ? strcat(result, "food "), (*found) = 1 : 0;
    res->linemate > 0 ? strcat(result, "linemate "), (*found) = 1 : 0;
    res->deraumere > 0 ? strcat(result, "deraumere "), (*found) = 1 : 0;
    res->sibur > 0 ? strcat(result, "sibur "), (*found) = 1 : 0;
    res->mendiane > 0 ? strcat(result, "mendiane "), (*found) = 1 : 0;
    res->phiras > 0 ? strcat(result, "phiras "), (*found) = 1 : 0;
    res->thystame > 0 ? strcat(result, "thystame "), (*found) = 1 : 0;
}

static void get_player_on_tile(game_t *game, char *result, int *found, int *val)
{
    player_t *tmp = game->player;
    int x = game->mp->map[val[3] - val[0]][val[2] + val[1]].x;
    int y = game->mp->map[val[3] - val[0]][val[2] + val[1]].y;

    for (; tmp; tmp = tmp->next) {
        if (x == tmp->coord.x && y == tmp->coord.y) {
            strcat(result, "player ");
            (*found) = 1;
        }
    }
}

static void is_res_on_tile(int *val,  game_t *game, char **result) {
    int found = 0;
    resources_t *res = NULL;

    if (val[3] - val[0] >= 0 && val[2] + val[1] >= 0 && val[2] + val[1] <
    game->mp->cols) {
        get_player_on_tile(game, (*result), &found, val);
        res = game->mp->map[val[3] - val[0]][val[2] + val[1]].res;
        get_result_on_tile(res, (*result), &found);
        if (found)
            if ((*result)[strlen(*result) - 1] == ' ')
                (*result)[strlen(*result) - 1] = '\0';
        strcat(*result, ",");
    }
}

void look_around_north(player_t *player, game_t *game, char *result) {
    int vision = get_vision_range(player->level); // vision = 3 pour niveau 1
    int x = player->coord.x;
    int y = player->coord.y;
    int val[4];

    for (int i = 1; i <= (vision / 2); i++) {
        for (int j = (-i); j <= i; j++) {
            val[0] = i;
            val[1] = j;
            val[2] = x;
            val[3] = y;
            is_res_on_tile(val, game, &result);
        }
    }
}

void look_around_south(player_t *player, game_t *game, char *result) {
    int vision = get_vision_range(player->level);
    int x = player->coord.x;
    int y = player->coord.y;
    int val[4];

    for (int i = 1; i <= (vision / 2); i++) {
        for (int j = (-i); j <= i; j++) {
            val[0] = -i;  // inverser pour regarder vers le sud
            val[1] = j;
            val[2] = x;
            val[3] = y;
            is_res_on_tile(val, game, &result);
        }
    }
}

void look_around_east(player_t *player, game_t *game, char *result) {
    int vision = get_vision_range(player->level);
    int x = player->coord.x;
    int y = player->coord.y;
    int val[4];

    for (int i = 1; i <= (vision / 2); i++) {
        for (int j = (-i); j <= i; j++) {
            val[0] = j;
            val[1] = i;  // inverser pour regarder vers l'est
            val[2] = x;
            val[3] = y;
            is_res_on_tile(val, game, &result);
        }
    }
}

void look_around_west(player_t *player, game_t *game, char *result) {
    int vision = get_vision_range(player->level);
    int x = player->coord.x;
    int y = player->coord.y;
    int val[4];

    for (int i = 1; i <= (vision / 2); i++) {
        for (int j = (-i); j <= i; j++) {
            val[0] = j;
            val[1] = -i;  // inverser pour regarder vers l'ouest
            val[2] = x;
            val[3] = y;
            is_res_on_tile(val, game, &result);
        }
    }
}

void look(char **args, int *client_fd, game_t *game)
{
    (void)args;
    player_t *tmp = game->player;
    char result[1024] = "["; // Initialisation du résultat

    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->fd == (*client_fd))
            break;
    if (tmp->orientation == NORTH)
        look_around_north(tmp, game, result);
    if (tmp->orientation == SOUTH)
        look_around_south(tmp, game, result);
    if (tmp->orientation == EAST)
        look_around_east(tmp, game, result);
    if (tmp->orientation == WEST)
        look_around_west(tmp, game, result);

    // Supprimer la dernière virgule et ajouter la fermeture du résultat
    if (result[strlen(result) - 1] == ',')
        result[strlen(result) - 1] = '\0';
    strcat(result, "]");
    dprintf(tmp->fd, "%s\n", result); // Envoi du résultat au client
}