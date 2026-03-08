/*
** EPITECH PROJECT, 2026
** world_init.c
** File description:
** Function to init a world
*/
#include "array.h"
#include "game/game.h"
#include "main.h"
#include "world/chunk.h"
#include "world/world.h"

int world_init(game_t *game, int size)
{
    world_t *world = &game->world;

    world->size_x = size;
    world->size_y = size;
    world->chunks = array_create((array_element_destroy_t)chunk_destroy);
    if (!world->chunks) {
        world_clean(world);
        return ERROR;
    }
    array_push(world->chunks, chunk_create((sfVector2i){0, 0}));
    if (!world->chunks->data[0]) {
        world_clean(world);
        return ERROR;
    }
    return SUCCESS;
}
