/*
** EPITECH PROJECT, 2026
** world_clean.c
** File description:
** Function to clean a world and free its resources
*/
#include <stdlib.h>
#include "world/world.h"

void world_clean(world_t *world)
{
    if (!world)
        return;
    if (world->map_path)
        free(world->map_path);
    world->destroying = true;
    array_destroy(world->chunks, 1);
}
