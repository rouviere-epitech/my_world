/*
** EPITECH PROJECT, 2026
** grid_init.c
** File description:
** Init the grid vertex arrays for the world
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Types.h>
#include <stdlib.h>
#include "world/grid.h"

void grid_destroy(grid_t *grid)
{
    free(grid->points);
    free(grid);
}
