/*
** EPITECH PROJECT, 2026
** world_clean.c
** File description:
** Function to clean a world and free its resources
*/
#include "world/world.h"

void world_clean(world_t *world)
{
    if (!world)
        return;
    world->destroying = true;
    array_destroy(world->chunks, 1);
}
