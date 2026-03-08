/*
** EPITECH PROJECT, 2026
** grid_update
** File description:
** Function to update grid projections
*/
#include "renderer/renderer.h"
#include "world/grid.h"
#include "world/tile.h"
#include "world/world.h"

static int max_of_4(int a, int b, int c, int d)
{
    int max = a;

    if (b > max)
        max = b;
    if (c > max)
        max = c;
    if (d > max)
        max = d;
    return max;
}

static void
grid_update_point_z(world_t *world, grid_point_t *point, int x, int y)
{
    tile_t *tile1 = world->tiles[tile_pos(world, x, y)];
    tile_t *tile2 = world->tiles[tile_pos(world, x + 1, y)];
    tile_t *tile3 = world->tiles[tile_pos(world, x, y + 1)];
    tile_t *tile4 = world->tiles[tile_pos(world, x + 1, y + 1)];

    point->pos.z =
        max_of_4(tile1->pos.z, tile2->pos.z, tile3->pos.z, tile4->pos.z);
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
