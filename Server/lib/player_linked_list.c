/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** player_linked_list
*/

#include "server.h"
#include <time.h>

void print_list(player_t *player);

static resources_t init_inventory(void)
{
    resources_t res;

    res.food = 10;
    res.linemate = 0;
    res.deraumere = 0;
    res.sibur = 0;
    res.mendiane = 0;
    res.phiras = 0;
    res.thystame = 0;
    return res;
}

static coordinate_t init_coordinates(coordinate_t coor)
{
    coordinate_t coord;

    coord.x = rand() % coor.x;
    coord.y = rand() % coor.y;
    printf("COOR x = %d, y = %d\n", coord.x, coord.y);
    return coord;
}

void update_team_infos(char *name, teams_t *teams)
{
    teams_t *tmp = teams;

    for(; tmp != NULL; tmp = tmp->next) {
        if (strcmp(teams->name, name) == 0) {
            tmp->nbr_player_connected++;
            tmp->nbr_slot_avalaible--;
        }
    }
}

int count_players(game_t *game)
{
    int counter = 0;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        counter += 1;
    }
    printf("counter = %d", counter);
    return (counter);
}

static player_t *new_player_node(int fd, teams_t *teams, coordinate_t coor)
{
    (void)teams;
    player_t *node = (player_t *)malloc(sizeof(player_t));

    if (node == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }
    node->fd = fd;
    node->fd_gui = 0;
    node->is_gui = false;
    node->is_connected = false;
    node->level = 1;
    node->team = NULL;
    node->coord = init_coordinates(coor);
    node->inventory = init_inventory();
    node->orientation = rand() % 3 + 0;
    node->status = ALIVE;
    node->queue = NULL;
    clock_gettime(CLOCK_REALTIME, &(node)->start_time);
    node->next = NULL;
   // update_team_infos(node->team, teams);
    printf("NEW USER CREATED -> [fd] = %d, [team] = %s, [level] = %d, [coord] = %d %d, [inventory] = %d %d\n", node->fd, node->team, node->level, node->coord.x, node->coord.y, node->inventory.food, node->inventory.deraumere);
    return node;
}

player_t *player_list(player_t **player, teams_t **teams, int fd, coordinate_t coor)
{
    player_t *new_node = new_player_node(fd, (*teams), coor);
    player_t *tmp = NULL;

    if ((*player) == NULL) {
        (*player) = new_node;
    } else {
        tmp = (*player);
        while (tmp->next != NULL) {
            tmp = tmp->next;
        }
        tmp->next = new_node;
    }
    // TODO command_pnw(game);
    return new_node;
}

// void print_list(player_t *player) {
//     player_t *tmp = player;
//     int i = 0;

//     while (tmp != NULL) {
//         printf("NEW USER CREATED %d -> [fd] = %d, [team] = %s, [level] = %d, [coord] = %d %d, [inventory] = %d %d\n", i, tmp->fd, tmp->team, tmp->level, tmp->coord.x, tmp->coord.y, tmp->inventory.food, tmp->inventory.deraumere);
//         tmp = tmp->next;
//         i++;
//     }
// }

void free_player_list(player_t **player)
{
    player_t *tmp = NULL;

    while ((*player) != NULL) {
        tmp = (*player)->next;
        free(*player);
        (*player) = tmp;
    }
}
