/*
** EPITECH PROJECT, 2026
** grid_init.c
** File description:
** Init the grid vertex arrays for the world
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Types.h>
#include <stdlib.h>
#include "world/contracts.h"
#include "world/grid.h"
#include "world/tile.h"
#include "world/world.h"

static void grid_init_points(grid_t *grid)
{
    for (int y = 0; y < grid->size_y; y++) {
        for (int x = 0; x < grid->size_x; x++) {
            grid->points[grid_point_pos(grid, x, y)].pos.x = x * TILE_SIZE;
            grid->points[grid_point_pos(grid, x, y)].pos.y = y * TILE_SIZE;
            grid->points[grid_point_pos(grid, x, y)].pos.z = 0;
            grid->points[grid_point_pos(grid, x, y)].projected_pos.x = 0;
            grid->points[grid_point_pos(grid, x, y)].projected_pos.y = 0;
        }
    }
}

grid_t *grid_create(world_t *world)
{
    grid_t *grid = malloc(sizeof(grid_t));

    if (!grid)
        return NULL;
    grid->size_x = world->size_x + 1;
    grid->size_y = world->size_y + 1;
    grid->points = malloc(sizeof(grid_point_t) * (grid->size_y * grid->size_x));
    if (!grid->points) {
        free(grid);
        return NULL;
    }
    grid_init_points(grid);
    return grid;
}
