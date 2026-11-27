/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** main
*/

#include "server.h"

int main(int ac, char **av)
{
    (void) ac;
    srand(time(NULL));

    return run_server(av);
}
