/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** map_test
*/

#include "my.h"

sfVector2f **map_test(void)
{
    int map[MAP_Y][MAP_X] = {
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 05, 03, 00},
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 00, 00, 00},
    };
    int **old_map = malloc(sizeof(int *) * MAP_Y);
    sfVector2f **new_map = NULL;

    for (int i = 0; i < MAP_Y; i++) {
        old_map[i] = malloc(sizeof(int) * MAP_X);
        for (int j = 0; j < MAP_X; j++)
            old_map[i][j] = map[i][j];
    }
    new_map = create_map(old_map);
    free_int(old_map);
    return new_map;
}
