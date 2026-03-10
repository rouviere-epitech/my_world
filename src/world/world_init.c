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
    world->target_block = NULL;
    world->target_face = NULL;
    world->destroying = false;
    for (int i = 0; i < 10; i++)
        world->surrounding_chunks[i] = NULL;
    world->chunks = array_create((array_element_destroy_t)chunk_destroy);
    if (!world->chunks) {
        world_clean(world);
        return ERROR;
    }
    world_register_interact_block(game);
    return SUCCESS;
}
