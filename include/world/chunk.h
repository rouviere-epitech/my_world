/*
** EPITECH PROJECT, 2026
** world/chunk.h
** File description:
** chunk structure definition
*/
#ifndef CHUNK_H
    #define CHUNK_H
    #include <SFML/Graphics.h>
    #include <array.h>
    #include "game/contracts.h"
    #include "world/contracts.h"
    #define CHUNK_SIZE 16
    #define CHUNK_HEIGHT 256

typedef struct chunk_s {
    array_t *blocks;
    sfVector2i pos;
} chunk_t;

chunk_t *chunk_create(sfVector2i *pos);
int chunk_init_platform(world_t *world, chunk_t *chunk);
void chunk_update(game_t *game, chunk_t *chunk);
void chunk_render(game_t *game, chunk_t *chunk);
void chunk_destroy(chunk_t *chunk);

#endif /* CHUNK_H */
