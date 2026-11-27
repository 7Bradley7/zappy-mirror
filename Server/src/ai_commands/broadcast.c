/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** broadcast
*/

#include "server.h"

static char *concat(char **args)
{
    char *result = "";
    int total_length = 0;
    int num_rows = count_elements_array(args);

    for (int i = 1; i < num_rows; i++)
        total_length += strlen(args[i]);
    result = (char *)malloc((total_length + (num_rows - 1)) * sizeof(char));
    result[0] = '\0';
    for (int i = 1; i < num_rows; i++) {
        if (i != 1)
            strcat(result, " ");            
        strcat(result, args[i]);
    }
    return result;
}

static char *send_message(player_t *sender, player_t *tmp, char *c, int direction) {
    printf("hiiii\n");
    if (tmp == sender)
        return NULL;
    // Allocate enough space for the message
    int size = snprintf(NULL, 0, "message %d, %s\n", direction, c);
    char *message = (char *)malloc(size + 1);
    // Create the message
    snprintf(message, size + 1, "message %d, %s\n", direction, c);
    // Send the message
    printf("HERE 3\n");
    (void)dprintf(tmp->fd, "%s\n", message);

    // Free the allocated memory
    printf("messg = %s\n", message);
    return message;
}

static char *broad(player_t *sender, player_t *tmp, char *c) {
    char *mess = NULL;

    for (; tmp != NULL; tmp = tmp->next) {
        if (tmp->coord.x == sender->coord.x && tmp->coord.y < sender->coord.y)
            return (send_message(sender, tmp, c, 4));
        else if (tmp->coord.x > sender->coord.x && tmp->coord.y < sender->coord.y)
            return (send_message(sender, tmp, c, 5));
        else if (tmp->coord.x > sender->coord.x && tmp->coord.y == sender->coord.y)
            return (send_message(sender, tmp, c, 6));
        else if (tmp->coord.x > sender->coord.x && tmp->coord.y > sender->coord.y)
            return (send_message(sender, tmp, c, 7));
        else if (tmp->coord.x == sender->coord.x && tmp->coord.y > sender->coord.y)
            return (send_message(sender, tmp, c, 0));
        else if (tmp->coord.x < sender->coord.x && tmp->coord.y > sender->coord.y)
            return (send_message(sender, tmp, c, 1));
        else if (tmp->coord.x < sender->coord.x && tmp->coord.y == sender->coord.y)
            return (send_message(sender, tmp, c, 2));
        else if (tmp->coord.x < sender->coord.x && tmp->coord.y < sender->coord.y)
            return (send_message(sender, tmp, c, 3));
    }
}

// static void send_message()
// {

// }

// static void broad(player_t *sender, player_t *tmp, char *c)
// {
//     for(; tmp != NULL; tmp = tmp->next) {
//         if (tmp == sender)
//             continue;
//         if (tmp->coord.x == sender->coord.x && tmp->coord.y < sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 4, c);
//         if (tmp->coord.x > sender->coord.x && tmp->coord.y < sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 5, c);
//         if (tmp->coord.x > sender->coord.x && tmp->coord.y == sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 6, c);
//         if (tmp->coord.x > sender->coord.x && tmp->coord.y > sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 7, c);
//         if (tmp->coord.x == sender->coord.x && tmp->coord.y > sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 0, c);
//         if (tmp->coord.x < sender->coord.x && tmp->coord.y > sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 1, c);
//         if (tmp->coord.x < sender->coord.x && tmp->coord.y == sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 2, c);
//         if (tmp->coord.x < sender->coord.x && tmp->coord.y < sender->coord.y)
//             (void)dprintf(tmp->fd, "message %d, %s\n", 3, c);
//     }
// }

void broadcast(char **args, int *client_fd, game_t *game)
{
    (void)args;
    char *c = concat(args);
    char *mess = NULL;
    player_t *sender = game->player;
    player_t *tmp = game->player;
        printf("HERE 1\n");
    if (count_players(game) <= 1)
        return;

    for(; sender != NULL; sender = sender->next)
        if (sender->fd == (*client_fd))
            break;
    mess = broad(sender, tmp, c);
        printf("HERE 2 %s\n", mess);

    command_pbc(game, (*client_fd), mess);
    free(c);
}
