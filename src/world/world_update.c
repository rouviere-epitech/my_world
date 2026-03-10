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
#include "world/chunk.h"
#include "world/world.h"

static chunk_t *create_chunk_from_pos(game_t *game, sfVector2i *chunk_pos)
{
    chunk_t *chunk = NULL;

    chunk = chunk_create(game->world.map_path, chunk_pos);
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

static int is_chunk_in_surrounding(chunk_t *chunk, chunk_t **surrounding_chunks)
{
    for (int i = 0; i < 9; i++) {
        if (surrounding_chunks[i] == chunk)
            return 1;
    }
    return 0;
}

static void unload_distant_chunks(game_t *game, world_t *world)
{
    chunk_t *chunk = NULL;

    for (int i = game->world.chunks->count - 1; i >= 0; i--) {
        chunk = game->world.chunks->data[i];
        if (!is_chunk_in_surrounding(chunk, world->surrounding_chunks)) {
            chunk_destroy(chunk);
            array_remove_element(game->world.chunks, chunk);
        }
    }
}

static int
update_surrounding_chunks(game_t *game, world_t *world, sfVector3f *pos)
{
    sfVector2i initial_chunk_pos = {0, 0};
    sfVector2i chunk_pos = {0, 0};
    int index = 0;

    initial_chunk_pos.x = floor(pos->x / CHUNK_SIZE);
    initial_chunk_pos.y = floor(pos->y / CHUNK_SIZE);
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            index = (i + 1) * 3 + (j + 1);
            chunk_pos.x = initial_chunk_pos.x + i;
            chunk_pos.y = initial_chunk_pos.y + j;
            world->surrounding_chunks[index] =
                get_or_create_chunk(game, &chunk_pos);
            chunk_update(game, world->surrounding_chunks[index]);
        }
    }
    return SUCCESS;
}

void world_update(game_t *game, world_t *world)
{
    update_surrounding_chunks(game, world, &game->camera.pos);
    unload_distant_chunks(game, world);
    world_update_target_block(game);
}
