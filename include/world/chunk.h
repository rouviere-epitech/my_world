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
    #include "camera/camera.h"
    #define CHUNK_SIZE 16
    #define CHUNK_HEIGHT 256
    #define BUFFER_LEN 8192

typedef struct chunk_s {
    array_t *blocks;
    sfVector2i pos;
    float camera_depth;
    char *path;
} chunk_t;

chunk_t *chunk_create(char *map_path, sfVector2i *pos);
int chunk_generate(game_t *game, chunk_t *chunk);
int chunk_init(game_t *game, chunk_t *chunk);
int chunk_load(game_t *game, chunk_t *chunk);
int chunk_save(chunk_t *chunk);
void chunk_update(game_t *game, chunk_t *chunk);
void chunk_render(game_t *game, chunk_t *chunk);
void chunk_destroy(chunk_t *chunk);
float chunk_calculate_depth(chunk_t *chunk, camera_t *camera);

#endif /* CHUNK_H */
