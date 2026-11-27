/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** player_linked_list
*/

#include "server.h"

void print_list_queue(queue_t *queue) {
    queue_t *tmp = queue;
    int i = 0;

    while (tmp != NULL) {
        for (int j = 0; tmp->cmd[j] != NULL; j += 1)
            printf("QUEUE %s\n", tmp->cmd[0]);
        tmp = tmp->next;
        i++;
    }
}

char **strarray_copy(char **src) {
    int count = 0;

    // Compter le nombre de chaînes dans le tableau source
    while (src[count] != NULL) {
        count++;
    }

    // Allouer de la mémoire pour le tableau de pointeurs
    char **dest = malloc((count + 1) * sizeof(char *));
    if (dest == NULL) {
        perror("malloc");
        return NULL;
    }

    // Copier chaque chaîne de caractères individuellement
    for (int i = 0; i < count; i++) {
        // Allouer de la mémoire pour la chaîne de caractères
        dest[i] = malloc((strlen(src[i]) + 1) * sizeof(char));
        if (dest[i] == NULL) {
            perror("malloc");
            // Libérer les chaînes déjà allouées en cas d'erreur
            for (int j = 0; j < i; j++) {
                free(dest[j]);
            }
            free(dest);
            return NULL;
        }
        // Copier la chaîne de caractères
        strcpy(dest[i], src[i]);
    }

    // Terminer le tableau avec NULL
    dest[count] = NULL;

    return dest;
}

void dequeue(queue_t **queue)
{
    if (queue == NULL) {
        printf("QUEUE IS EMPTY\n");
        return;
    }

    queue_t *old_head = (*queue);
    (*queue) = ((*queue))->next;

    // free_strarray(old_head->cmd);
    // free(old_head);
}

static queue_t *new_queue_node(char **args)
{
    queue_t *node = (queue_t *)malloc(sizeof(queue_t));

    if (node == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }
    node->cmd = strarray_copy(args);
    clock_gettime(CLOCK_REALTIME, &(node)->start_time_queue);
    node->is_launch = false;
    node->next = NULL;
    return node;
}

queue_t *queue_list(queue_t **queue, char **args)
{
    queue_t *new_node = new_queue_node(args);
    queue_t *tmp = NULL;
    queue_t *tmp_node = (*queue);
    int counter = 0;

    if ((*queue) == NULL) {
        (*queue) = new_node;
    } else {
        tmp = (*queue);
        while (tmp->next != NULL)
            tmp = tmp->next;
        tmp->next = new_node;
    }
    print_list_queue((*queue));
    return new_node;
}
