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
    sfVector2i chunk_pos = {0, 0};
    chunk_t *chunk = NULL;

    world->size_x = size;
    world->size_y = size;
    world->target_block = NULL;
    world->chunks = array_create((array_element_destroy_t)chunk_destroy);
    if (!world->chunks) {
        world_clean(world);
        return ERROR;
    }
    chunk = chunk_create(&chunk_pos);
    if (!chunk || array_push(world->chunks, chunk) == ERROR) {
        world_clean(world);
        return ERROR;
    }
    chunk_init_platform(game, chunk);
    world_register_interact_block(game);
    return SUCCESS;
}
