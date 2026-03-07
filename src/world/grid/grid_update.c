/*
** EPITECH PROJECT, 2026
** grid_update
** File description:
** Function to update grid projections
*/
#include "renderer/renderer.h"
#include "world/grid.h"

void grid_update(grid_t *grid, renderer_t *renderer)
{
    grid_point_t *point = NULL;

    for (int y = 0; y < grid->size_y; y++) {
        for (int x = 0; x < grid->size_x; x++) {
            point = &grid->points[grid_point_pos(grid, x, y)];
            point->projected_pos =
                renderer_project_point(renderer, &point->pos);
        }
    }
}
