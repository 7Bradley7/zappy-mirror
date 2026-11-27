/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** take_object_command
*/

#include "commands.h"

void update_inventory(int *inventory_res, int *map_res, bool *found)
{
    printf("EATING...\n");
    *inventory_res += *map_res;
    *map_res = 0;
    *found = true;
}

static bool handle_ressources(player_t *player, resources_t *res, const char *resource)
{
    bool found = false;

    if (strcmp(resource, "food") == 0)
        update_inventory(&player->inventory.food, &res->food, &found);
    if (strcmp(resource, "deraumere") == 0)
        update_inventory(&player->inventory.deraumere, &res->deraumere, &found);
    if (strcmp(resource, "linemate") == 0)
        update_inventory(&player->inventory.linemate, &res->linemate, &found);
    if (strcmp(resource, "mendiane") == 0)
        update_inventory(&player->inventory.mendiane, &res->mendiane, &found);
    if (strcmp(resource, "phiras") == 0)
        update_inventory(&player->inventory.phiras, &res->phiras, &found);
    if (strcmp(resource, "sibur") == 0)
        update_inventory(&player->inventory.sibur, &res->sibur, &found);
    if (strcmp(resource, "thystame") == 0)
        update_inventory(&player->inventory.thystame, &res->thystame, &found);
    return found;
}

void take_objects(char **args, int *client_fd, game_t *game)
{
    printf("THERE IS A PB \n");
    int x = 0;
    int y = 0;
    player_t *tmp = game->player;
    printf("here\n");
    for (int i = 0; args[i] != NULL; i += 1) {
        printf("-----%s\n", args[i]);
    }
    printf("HUUHUUH\n");
    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->fd == (*client_fd))
            break;
    }
    x = tmp->coord.x;
    y = tmp->coord.y;
    if (handle_ressources(tmp, game->mp->map[x][y].res, args[1]) == false) {
        printf("ressource not found\n");
    }
    printf("INVENTAIRE AFTER\n");
    command_pin(game, (*client_fd));
    write(tmp->fd, "ok", strlen("ok"));
}
