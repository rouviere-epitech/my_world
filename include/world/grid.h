/*
** EPITECH PROJECT, 2026
** world/grid.h
** File description:
** Grid structure definition
*/
#ifndef GRID_H
    #define GRID_H
    #include <SFML/Graphics.h>
    #include "world/contracts.h"
    #include "renderer/renderer.h"

typedef struct grid_point_s {
    sfVector3f pos;
    sfVector2f projected_pos;
} grid_point_t;

typedef struct grid_s {
    grid_point_t *points;
    int size_x;
    int size_y;
} grid_t;

grid_t *grid_create(world_t *world);
int grid_point_pos(grid_t *grid, int x, int y);
void grid_update(world_t *world, grid_t *grid, renderer_t *renderer);
void grid_destroy(grid_t *grid);

#endif /* GRID_H */
