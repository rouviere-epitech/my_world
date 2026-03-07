/*
** EPITECH PROJECT, 2026
** tile_update.c
** File description:
** Function to update a tile
*/
#include <SFML/Graphics.h>
#include "main.h"
#include "world/contracts.h"
#include "world/grid.h"
#include "world/tile.h"

static void get_quad_corner(int i, int *dx, int *dy)
{
    static const int corners[4][2] = {{0, 0}, {1, 0}, {1, 1}, {0, 1}};

    *dx = corners[i][0];
    *dy = corners[i][1];
}

int tile_update(grid_t *grid, tile_t *tile)
{
    int x = 0;
    int y = 0;
    int dx = 0;
    int dy = 0;
    sfVertex *vertex;

    for (int i = 0; i < 4; i++) {
        get_quad_corner(i, &dx, &dy);
        x = tile->pos.x + dx;
        y = (int)tile->pos.y + dy;
        vertex = sfVertexArray_getVertex(tile->skeleton, i);
        vertex->position =
            grid->points[grid_point_pos(grid, x, y)].projected_pos;
    }
    return SUCCESS;
}
