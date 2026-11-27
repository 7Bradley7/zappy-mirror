/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** incantation
*/

#include "server.h"

static bool check_inventory_for_incantation(player_t *player,
const int *rule_inc)
{
    int valid = 0;

    player->inventory.linemate >= rule_inc[0] ? valid++ : 0;
    player->inventory.deraumere >= rule_inc[1] ? valid++ : 0;
    player->inventory.sibur >= rule_inc[2] ? valid++ : 0;
    player->inventory.mendiane >= rule_inc[3] ? valid++ : 0;
    player->inventory.phiras >= rule_inc[4] ? valid++ : 0;
    player->inventory.thystame >= rule_inc[5] ? valid++ : 0;
    if (valid == 6)
        return true;
    return false;
}

static int player_valid_on_tile(player_t *current_player,
game_t *game, const int *rule_inc)
{
    int nbr_on_tile = 1;
    player_t *other_player = game->player;

    for(; other_player != NULL; other_player = other_player->next)
        (other_player->fd != current_player->fd) &&
        (other_player->level == current_player->level) &&
        (other_player->coord.x == current_player->coord.x) &&
        (other_player->coord.y == current_player->coord.y) &&
        check_inventory_for_incantation(other_player, rule_inc) == true ?
        nbr_on_tile++ : 0;
    return nbr_on_tile;
}

static void update_inventory(player_t *player, const int *rule_inc)
{
    player->inventory.linemate -= rule_inc[0];
    player->inventory.linemate < 0 ? player->inventory.linemate = 0 : 0;
    player->inventory.deraumere -= rule_inc[1];
    player->inventory.deraumere < 0 ? player->inventory.deraumere = 0 : 0;
    player->inventory.sibur -= rule_inc[2];
    player->inventory.sibur < 0 ? player->inventory.sibur = 0 : 0;
    player->inventory.mendiane -= rule_inc[3];
    player->inventory.mendiane < 0 ? player->inventory.mendiane = 0 : 0;
    player->inventory.phiras -= rule_inc[4];
    player->inventory.phiras < 0 ? player->inventory.phiras = 0 : 0;
    player->inventory.thystame -= rule_inc[5];
    player->inventory.thystame < 0 ? player->inventory.thystame = 0 : 0;
    player->level += 1;
}

static void new_level(game_t *game, player_t *current_player, const int *rule_inc)
{
    player_t *other_player = game->player;

    update_inventory(current_player, rule_inc);
    for(; other_player != NULL; other_player = other_player->next)
        if ((other_player->fd != current_player->fd) &&
        (other_player->level == current_player->level) &&
        (other_player->coord.x == current_player->coord.x) &&
        (other_player->coord.y == current_player->coord.y)) {
            update_inventory(other_player, rule_inc);
        }
}

static void check_level(game_t *game, player_t *c_player)
{
    bool is_valid = false;

    c_player->level == 1 && player_valid_on_tile(c_player, game, RESS_RULES[0]) >= 1
    ? new_level(game, c_player, RESS_RULES[0]), is_valid = true : 0;
    c_player->level == 2 && player_valid_on_tile(c_player, game, RESS_RULES[1]) >= 2 ?
    new_level(game, c_player, RESS_RULES[1]), is_valid = true : 0;
    c_player->level == 3 && player_valid_on_tile(c_player, game, RESS_RULES[2]) >= 2 ?
    new_level(game, c_player, RESS_RULES[2]), is_valid = true : 0;
    c_player->level == 4 && player_valid_on_tile(c_player, game, RESS_RULES[3]) >= 4 ?
    new_level(game, c_player, RESS_RULES[3]), is_valid = true : 0;
    c_player->level == 5 && player_valid_on_tile(c_player, game, RESS_RULES[4]) >= 4 ?
    new_level(game, c_player, RESS_RULES[4]), is_valid = true : 0;
    c_player->level == 6 && player_valid_on_tile(c_player, game, RESS_RULES[5]) >= 6 ?
    new_level(game, c_player, RESS_RULES[5]), is_valid = true : 0;
    c_player->level == 7 && player_valid_on_tile(c_player, game, RESS_RULES[6]) >= 6 ?
    new_level(game, c_player, RESS_RULES[6]), is_valid = true : 0;
}

void incantation(char **args, int *client_fd, game_t *game)
{
    (void)args;
    player_t *current_player = game->player;

   // command_pic(game, client_fd, );
    for(; current_player != NULL; current_player = current_player->next)
        if (current_player->fd == (*client_fd))
            break;
    check_level(game, current_player);
    command_plv(game, (*client_fd));
    printf("INCANTATION IS FINISH\n");
}
