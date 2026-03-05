/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** create_map
*/

#include "my.h"

sfVector2f **create_map(int **old_map)
{
    sfVector2f **new_map = NULL;
    sfVector2f point = {0, 0};

    if (!old_map)       
        return NULL;
    new_map = malloc(MAP_Y * sizeof(sfVector2f *));
    if (!new_map)
        return NULL;
    for (int y = 0; y < MAP_Y; y++) {
        new_map[y] = malloc(MAP_X * sizeof(sfVector2f));
        for (int x = 0; x < MAP_X; x++) {
            point = project_iso_point(x, y, old_map[y][x]);
            new_map[y][x].x = point.x * SCALE + OFFSET_X;
            new_map[y][x].y = (sinf(0.610865f) * (y + x) * SCALE)
                - old_map[y][x] * Z_SCALE + OFFSET_Y;
        }
    }
    return new_map;
}
