/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** free_functions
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
