/*
** EPITECH PROJECT, 2026
** world_update.c
** File description:
** Update the world state
*/
#include <SFML/System/Vector2.h>
#include <SFML/System/Vector3.h>
#include <math.h>
#include "game/game.h"
#include "main.h"
#include "utils.h"
#include "world/chunk.h"
#include "world/world.h"

static chunk_t *create_chunk_from_pos(game_t *game, sfVector2i *chunk_pos)
{
    chunk_t *chunk = NULL;

    chunk = chunk_create(chunk_pos);
    if (!chunk || array_push(game->world.chunks, chunk) == ERROR) {
        chunk_destroy(chunk);
        return NULL;
    }
    chunk_init(game, chunk);
    return chunk;
}

static chunk_t *get_or_create_chunk(game_t *game, sfVector2i *chunk_pos)
{
    chunk_t *chunk = NULL;

    for (int i = 0; i < game->world.chunks->count; i++) {
        chunk = game->world.chunks->data[i];
        if (chunk->pos.x == chunk_pos->x && chunk->pos.y == chunk_pos->y)
            return chunk;
    }
    chunk = create_chunk_from_pos(game, chunk_pos);
    return chunk;
}

static int create_surrounding_chunks(game_t *game, sfVector3f *pos)
{
    sfVector2i initial_chunk_pos = {0, 0};
    sfVector2i chunk_pos = {0, 0};

    initial_chunk_pos.x = floor(pos->x / CHUNK_SIZE);
    initial_chunk_pos.y = floor(pos->y / CHUNK_SIZE);
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            chunk_pos.x = initial_chunk_pos.x + i;
            chunk_pos.y = initial_chunk_pos.y + j;
            get_or_create_chunk(game, &chunk_pos);
        }
    }
    return SUCCESS;
}

void world_update(game_t *game, world_t *world)
{
    vector3i_t pos = get_block_pos_from_vector(&game->camera.pos);
    chunk_t *chunk = world_get_chunk_at(&game->world, &pos);

    if (!chunk || chunk != world->last_chunk) {
        create_surrounding_chunks(game, &game->camera.pos);
        if (!chunk)
            chunk = world_get_chunk_at(&game->world, &pos);
        world->last_chunk = chunk;
    }
    for (int i = 0; i < world->chunks->count; i++) {
        chunk_update(game, world->chunks->data[i]);
    }
    world_update_target_block(game);
}
