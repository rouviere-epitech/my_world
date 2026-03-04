/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/

#include "my.h"

int print_map(sfVector2f **new_map)
{
    if (!new_map || !new_map[0])
        return 1;
    for (int i = 0; i < MAP_Y; i++) {
        for (int j = 0; j < MAP_X; j++) {
            my_putstr("x: ");
            my_put_nbr(new_map[i][j].x);
            my_putstr(" y: ");
            my_put_nbr(new_map[i][j].y);
            my_putstr("     ");
        }
        my_putstr("\n");
    }
    return 0;
}
