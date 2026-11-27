/*
** EPITECH PROJECT, 2024
** Zappy [WSL: fedora]
** File description:
** count_nb
*/

int count_int(int nb)
{
    int count = 0;

    if (nb == 0)
        return 1;
    while (nb > 0) {
        nb = nb / 10;
        count = count + 1;
    }
    return count;
}

