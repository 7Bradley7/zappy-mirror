/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** fork_command
*/

#include "server.h"
#include <unistd.h>
#include <sys/wait.h>
// TODO ./zappy_ai -p port -n name -h machine
void remove_newlines(char *str);
void remove_invisible_chars(char *str);

static int malloc_str(game_t *game, player_t *player)
{
    int spaces = 15;
    int exec = strlen("./zappy_ai");
    int port = count_int(game->port);
    int team = strlen(player->team);
    int machine = strlen("127.0.0.1");
    int cmd_len = spaces + port + team + machine + exec;
    return cmd_len;
}

static char *create_command(game_t *game, player_t *player)
{
    char *cmd = malloc(sizeof(char) * ((malloc_str(game, player)) + 1));

    cmd[malloc_str(game, player)] = '\0';
    strcpy(cmd, "./zappy_ai ");
    strcat(cmd, "-p ");
    strcat(cmd, convert_int(game->port));
    strcat(cmd, " -n ");
    strcat(cmd, player->team);
    strcat(cmd, " -h ");
    strcat(cmd, "127.0.0.1");
    return cmd;
}

static void wait_for_child(pid_t pid) {
    int status;

    if (waitpid(pid, &status, 0) > 0) {
        printf("Le processus enfant s'est terminé avec succès.\n");
    } else {
        perror("waitpid failed");
    }
    return;
}

static void process(game_t *game, player_t *player)
{
    printf("Entering process function\n");
    pid_t pid = fork();
    printf("Fork called, PID: %d\n", pid);
    char *command_arguments = create_command(game, player);
    printf("cmd = [%s]\n", command_arguments);
    char **tab_args = str_tok_word_array(command_arguments, " ");
    char *exec_args[] = {"./zappy_ai", "-p", "3335", "-n", "Team2", "-h", "127.0.0.1", NULL};

    for (int i = 0; tab_args[i] != NULL; i += 1) {
        remove_invisible_chars(tab_args[i]);
        remove_newlines(tab_args[i]);
        printf("str%d = |%s|\n", i, tab_args[i]);
    }
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {
        printf("In child process, PID: %d\n", getpid());
        printf("ALMOST\n");
        execve("./zappy_ai", tab_args, NULL);
        perror("execve failed");
        exit(EXIT_FAILURE);  // Ensure child process exits if execve fails
    } else {
        printf("In parent process, waiting for child with PID: %d\n", pid);
        // wait_for_child(pid);
    }
    printf("Exiting process function\n");
}

void fork_player(char **args, int *client_fd, game_t *game)
{
    printf("WE ARE FORKING !!!!!\n");
    (void)args;
    player_t *tmp = game->player;
    teams_t *team = game->teams;
    player_t *tmp_player = game->player;

    for(; tmp_player != NULL; tmp_player = tmp_player->next)
        if (tmp_player->fd == (*client_fd))
            break;
    command_pfk(game, (*client_fd));
    command_enw(game, (*client_fd));
    for(; tmp != NULL; tmp = tmp->next)
        if (tmp->fd_gui == (*client_fd))
            break;

    for (; team != NULL; team = team->next)
        if (strcmp(team->name, tmp_player->team) == 0) {
            team->nbr_slot_avalaible += 1;
            break;
        }
    process(game, tmp_player);
    team->nbr_slot_avalaible -= 1;
    command_ebo(game);
    write(tmp_player->fd, "ok\n", 3);
}
