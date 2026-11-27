/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** handle_commands
*/

#include "server.h"
#include "commands.h"
#include "zappy.h"

void stock_player_cmds(char **args, int *client_fd, game_t *game)
{
    player_t *tmp = game->player;
    int counter = 0;
    queue_t *tmp_node = NULL;

    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->fd == (*client_fd)) {
            tmp_node = tmp->queue;
            for(; tmp_node != NULL; tmp_node = tmp_node->next) {
                printf("--------in for %d\n", counter);
                if (counter > 10) {
                    printf("NO COMMANDS ALLOWED\n");
                    return;
                }
                counter += 1;
            }
            if (counter < 10) {
                printf("JIJIJIJI\n");
                queue_list(&(tmp)->queue, args);
            }
        }
}

bool check_player_is_dead(int *client_fd, game_t *game)
{
    bool is_current_player = false;
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->fd == (*client_fd))
            is_current_player = true;
        if (is_current_player == true && tmp->status == DEAD)
            return true;
    }
    return false;
}


bool check_player_is_connected(char **args, int *client_fd, game_t *game)
{
    player_t *tmp = game->player;
    teams_t *team_tmp = game->teams;

    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->fd == (*client_fd))
            break;
            printf("HAHA\n");
    if (tmp->is_connected == true) 
        return true;
            printf("HEHE\n");
    for(; team_tmp != NULL; team_tmp = team_tmp->next) {
        if (strcmp(team_tmp->name, args[0]) == 0) {
            printf("JE SUIS ICIIIIIII |%s|\n", args[0]);
            tmp->team = strdup(team_tmp->name);
            update_team_infos(tmp->team, team_tmp);
            printf("TEAMSNAME tmp + %s\n", tmp->team);
            printf("TEAMSNAME temp_tmp + %s\n", team_tmp->name);
            // tmp->team = strdup(team_tmp->name);
            tmp->is_connected = true;
           //dprintf(tmp->fd, "CONNECTION ACCEPTED \n");
            // dprintf(tmp->fd, "3\n");
            dprintf(tmp->fd, "3\n%d %d\n", game->mp->cols, game->mp->rows);
            //write(tmp->fd);
            command_pnw(game, (*client_fd));
            command_pin(game, (*client_fd));
            command_ppo(game, *(client_fd));
            printf("hu\n");
            return true;
        }
    }
    // ! A gérer -> close ferme aussi le server
    dprintf(tmp->fd, "CONNECTION NON ACCEPTED \n");
    return false;
}

bool check_gui(game_t *game, char **args, int *client_fd)
{
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true) {
            check_player_is_connected(args, client_fd, game);
            return true;
        }
    }
    return false;
}

bool init_player_gui(game_t *game, int *client_fd, char **args)
{
    player_t *tmp = game->player;

    for(; tmp != NULL; tmp = tmp->next) {
        if (tmp->is_gui == true)
            return false;
        if (tmp->fd == (*client_fd))
            break;
    }
    if (strcmp("GRAPHIC", args[0]) == 0) {
        tmp->fd_gui = tmp->fd;
        tmp->is_gui = true;
        tmp->is_connected = true;
        dprintf(tmp->fd_gui, "CONNECTION ACCEPTED \n");
        command_msz(game);
        command_bct(game);
        command_tna(game);
        printf(" RETURN ICI\n");
        return true;
    }
}

static void commands_management(char **args, int *client_fd,
game_t *game)
{
    player_t *tmp_player = game->player;

    for(; tmp_player != NULL; tmp_player = tmp_player->next)
        if (tmp_player->fd == (*client_fd))
            break;

    if (count_elements_array(args) == 0)
        return;
    if (init_player_gui(game, client_fd, args) == true) {
        return;
    }
    if (check_gui(game, args, client_fd) == false) {
        printf("ERROR: No GUI connected\n");
    }

    // ! Check si le player est connecté

    // ! Check si le player est dead
    if (check_player_is_dead(client_fd, game) == true) {
        for (int i = 0; args[i]; i++)
            free(args[i]);
        free(args);
        return;
    }

    for (size_t i = 0; ALL_CMD[i].all_cmd; i++) {
        printf("args|%s|\n", args[0]);
        if (tmp_player->is_gui == false && strcmp(ALL_CMD[i].all_cmd, args[0]) == 0) {
            printf("ceci ets un printf\n");
            stock_player_cmds(args, client_fd, game);
            return;
        }
        if (tmp_player->is_gui == true) {
            process_command(client_fd, args, game);
            // stock_player_cmds(args, client_fd, game);
          //  command_bct_tile(client_fd, game, 0 ,0);
            return;
        }
    }
    for (int i = 0; args[i]; i++)
        free(args[i]);
    free(args);
}

static void trim_str(char *str)
{
    int len = strlen(str);
    bool outside_quotes = true;

    for (int i = 0; i < len; i++) {
        if (outside_quotes && str[i] == ' ')
            str[i] = '\t';
        if (str[i] == '"')
            outside_quotes = (!outside_quotes);
    }
}

void remove_newlines(char *str)
{
    char *src;
    char *dst;

    if (str == NULL)
        return;
    src = str;
    dst = str;
    while (*src) {
        if (*src != '\n')
            *dst++ = *src;
        src++;
    }
    *dst = '\0';
}

void remove_invisible_chars(char *str)
{
    char *src;
    char *dst;
    int need_space = 0;

    if (str == NULL)
        return;
    src = str;
    dst = str;

    while (*src) {
        if (!isspace(*src)) {
            if (need_space) {
                *dst++ = ' ';
                need_space = 0;
            }
            *dst++ = *src;
        } else {
            if (dst != str && !isspace(*(dst - 1))) {
                need_space = 1;
            }
        }
        src++;
    }
    *dst = '\0';
}

static char **format_input(int *client_fd, char **args)
{
    int len = 0;
    char *input = malloc(MAX_COMMAND_LENGTH + 1);

    if (input == NULL)
        return NULL;
    len = read(*client_fd, input, MAX_COMMAND_LENGTH);
   printf("input [%s]\n", input);
    if (len < 0)
        return NULL;
    input = realloc(input, strlen(input) + 1);
    if (input == NULL)
        return NULL;
    remove_newlines(input);
    remove_invisible_chars(input);
    args = str_tok_word_array(input, " ");
    free(input);
    return args;
}

void handle_commands(server_t *info, game_t *game)
{
    char **args = NULL;
    for (int i = 0; i < MAX_FDS; i += 1) {
        if (NEW_INPUT) {
        //    printf("1\n");
            args = format_input(&info->used_fds[i], args);
        //    printf("2\n");
            commands_management(args, &info->used_fds[i], game);
        //    printf("3\n");
        }
    }
    // printf("4\n");
    handling_commands_execution(game, args);
    // printf("5\n");
}
