/*
** EPITECH PROJECT, 2026
** grid_update
** File description:
** Function to update grid projections
*/
#include <limits.h>
#include "renderer/renderer.h"
#include "world/grid.h"
#include "world/tile.h"
#include "world/world.h"

static void grid_update_point_z_tile(grid_point_t *point, tile_t *tile)
{
    if (tile->pos.z > point->pos.z)
        point->pos.z = tile->pos.z;
}

static void
grid_update_point_z(world_t *world, grid_point_t *point, int x, int y)
{
    tile_t *tile = NULL;

    point->pos.z = INT_MIN;
    if (x < world->size_x && y < world->size_y) {
        tile = world->tiles[tile_pos(world, x, y)];
        grid_update_point_z_tile(point, tile);
    }
    if (x > 0 && y < world->size_y) {
        tile = world->tiles[tile_pos(world, x - 1, y)];
        grid_update_point_z_tile(point, tile);
    }
    if (x < world->size_x && y > 0) {
        tile = world->tiles[tile_pos(world, x, y - 1)];
        grid_update_point_z_tile(point, tile);
    }
    if (x > 0 && y > 0) {
        tile = world->tiles[tile_pos(world, x - 1, y - 1)];
        grid_update_point_z_tile(point, tile);
    }
}

void grid_update(world_t *world, grid_t *grid, renderer_t *renderer)
{
    grid_point_t *point = NULL;

    for (int y = 0; y < grid->size_y; y++) {
        for (int x = 0; x < grid->size_x; x++) {
            point = &grid->points[grid_point_pos(grid, x, y)];
            grid_update_point_z(world, point, x, y);
            point->projected_pos =
                renderer_project_point(renderer, &point->pos);
        }
    }
}
