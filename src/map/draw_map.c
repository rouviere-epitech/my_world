/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/

#include "my.h"

static void check_draw(sfRenderWindow *window, sfVector2f **map, int x, int y)
{
    sfVertexArray *line = NULL;

    if (x + 1 < MAP_X) {
        line = create_line(&map[y][x], &map[y][x + 1]);
        sfRenderWindow_drawVertexArray(window, line, NULL);
        sfVertexArray_destroy(line);
    }
    if (y + 1 < MAP_Y) {
        line = create_line(&map[y][x], &map[y + 1][x]);
        sfRenderWindow_drawVertexArray(window, line, NULL);
        sfVertexArray_destroy(line);
    }
}

int draw_map(sfRenderWindow *window, sfVector2f **map)
{
    for (int y = 0; y < MAP_Y; y++)
        for (int x = 0; x < MAP_X; x++)
            check_draw(window, map, x, y);
    return 0;
}
