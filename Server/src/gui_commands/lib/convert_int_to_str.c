/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** convert_int_to_str
*/

#include <stdlib.h>
#include <stddef.h>

int count_int(int nb);

char *convert_int(int nb)
{
    int size = count_int(nb);
    char *str = malloc(sizeof(char) * (size + 1));

    if (!str) {
        return NULL;
    }
    str[size] = '\0';

    if (nb == 0) {
        str[0] = '0';
    } else {
        while (size--) {
            str[size] = nb % 10 + '0';
            nb = nb / 10;
        }
    }
    return str;
}
