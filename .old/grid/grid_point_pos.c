/*
** EPITECH PROJECT, 2026
** grid_point_pos.c
** File description:
** Get grid_point position in world array
*/
#include "world/contracts.h"
#include "world/grid.h"

int grid_point_pos(grid_t *grid, int x, int y)
{
    return y * grid->size_x + x;
}
