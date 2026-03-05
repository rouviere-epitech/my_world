/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/

#include "my.h"

void free_int(int **map)
{
    if (!map)
        return;
    for (int i = 0; i < MAP_Y; i++)
        free(map[i]);
    free(map);
}

void free_vector(sfVector2f **map)
{
    if (!map)
        return;
    for (int i = 0; i < MAP_Y; i++)
        free(map[i]);
    free(map);
}
