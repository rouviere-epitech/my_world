/*
** EPITECH PROJECT, 2026
** world/world.h
** File description:
** World structure definition
*/
#ifndef WORLD_H
    #define WORLD_H
    #include <SFML/Graphics/Types.h>
    #include "array.h"
    #include "vector3i.h"
    #include "world/contracts.h"
    #include "game/contracts.h"

typedef struct world_s {
    int size_x;
    int size_y;
    array_t *chunks;
    block_t *target_block;
    block_face_t *target_face;
} world_t;

int world_init(game_t *game, int size);
void world_update(game_t *game, world_t *world);
void world_render(game_t *game, world_t *world);
void world_clean(world_t *world);
chunk_t *world_get_chunk_at(world_t *world, vector3i_t *pos);
block_t *world_get_block_at(world_t *world, vector3i_t *pos);
void world_update_target_block(game_t *game);
void world_register_interact_block(game_t *game);

#endif /* WORLD_H */
