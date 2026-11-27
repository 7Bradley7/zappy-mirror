/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** player_linked_list
*/

#include "server.h"

void print_list(teams_t *player);

// static int get_nbr_max_player_per_team(char **params)
// {
//     int i = 0;
//     for (; params[i]; i++) {
//         if (strcmp(params[i], "-c") == 0)
//             break;
//     }
//     return atoi(params[i + 1]);
// }

static teams_t *new_team_node(char **params, char *name, game_t *game)
{
    teams_t *node = (teams_t *)malloc(sizeof(teams_t));

    (void)params;
    if (node == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }
    node->nbr_player_connected = 0;
    node->nbr_slot_avalaible = 1;
    node->max_player = game->max_clients;
    node->name = strdup(name);
    return node;
}

static teams_t *team_list(teams_t **team, char **params, char *name, game_t *game)
{
    teams_t *new_node = new_team_node(params, name, game);
    teams_t *tmp = NULL;

    if ((*team) == NULL) {
        (*team) = new_node;
    } else {
        tmp = (*team);
        while (tmp->next != NULL)
            tmp = tmp->next;
        tmp->next = new_node;
    }
    return new_node;
}

char **extract_names(int argc, char **argv, int *name_count)
{
    int start = -1;
    int end = -1;
    char **names = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0)
            start = i + 1;
        else if (start != -1 && argv[i][0] == '-') {
            end = i;
            break;
        }
    }
    if (start == -1) {
        (*name_count) = 0;
        return NULL;
    }
    end == -1 ? end = argc : -1;
    (*name_count) = end - start;
    names = (char **)malloc(((*name_count)) * sizeof(char *));
    for (int i = 0; i < (*name_count); i++)
        names[i] = strdup(argv[start + i]);
    return names;
}

static void error_handling(game_t *game, int nbr_team)
{
    if (nbr_team > 100) {
        printf("error -n : too many team\n");
        exit(84);
    }

    // ? Check si 2 teams ont le même nom
    int i = 0;
    for(teams_t *tmp = game->teams; tmp != NULL; tmp = tmp->next) {
        for(teams_t *tmp2 = game->teams; tmp2 != NULL; tmp2 = tmp2->next) {
            if (strcmp(tmp->name, tmp2->name) == 0)
                i++;
            if (strcmp(tmp->name, tmp2->name) == 0 && i >= 2) {
                printf("%s - %s\n", tmp->name, tmp2->name);
                printf("error -n : same team name\n");
                exit(84);
            }
        }
        i = 0;
    }
    // ? Check taille des noms des teams
    for (teams_t *tmp = game->teams; tmp != NULL; tmp = tmp->next) {
        if (strlen(tmp->name) > 25) {
            printf("error -n : name too many long (max .25)\n");
            exit(84);
        }
    }
}

void team_init_default(game_t *game, char **params)
{
    int name_count = 0;
    int ac = count_elements_array(params);
    char *teams[5] = {"Team1", "Team2", "Team3", "Team4"};

    extract_names(ac, params, &name_count);
    printf("namecount %d\n", name_count);

    if (name_count == 0) {
        for (int i = 0; i < (4 - name_count); i++)
            team_list(&(game)->teams, teams, teams[i], game);
        for (teams_t *tmp = game->teams; tmp != NULL; tmp = tmp->next) {
            printf("team is = %s\n", tmp->name);
        }
        return;
    }
}


void team_init(game_t *game, char **params)
{
    int name_count = 0;
    int ac = count_elements_array(params);
    char **names = NULL;
    char *teams[5] = {"Team1", "Team2", "Team3", "Team4"};

    names = extract_names(ac, params, &name_count);
    printf("namecount %d\n", name_count);
    if (name_count > 0)
        for (int i = 0; i < name_count; i++)
            team_list(&(game)->teams, params, names[i], game);
        
    if (name_count == 0) {
        for (int i = 0; i < (4 - name_count); i++)
            team_list(&(game)->teams, teams, teams[i], game);
        for (teams_t *tmp = game->teams; tmp != NULL; tmp = tmp->next) {
            printf("team is = %s\n", tmp->name);
        }
        return;
    }

    if (name_count < 2) {
        printf("is in if\n");
        for (int i = 0; i < (2 - name_count); i++)
            team_list(&(game)->teams, teams, teams[i], game);
        for (teams_t *tmp = game->teams; tmp != NULL; tmp = tmp->next) {
            printf("team is = %s\n", tmp->name);
        }
        return;
    }

    for (teams_t *tmp = game->teams; tmp != NULL; tmp = tmp->next) {
        printf("team is = %s\n", tmp->name);
    }
    error_handling(game, name_count);
}
