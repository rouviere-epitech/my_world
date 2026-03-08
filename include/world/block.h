/*
** EPITECH PROJECT, 2026
** world/block.h
** File description:
** Block structure definition
*/
#ifndef BLOCK_H
    #define BLOCK_H
    #include <SFML/Graphics.h>
    #include "vector3i.h"
    #include "game/contracts.h"
    #include <stdbool.h>
    #define BLOCK_SIZE 32

typedef struct block_face_s {
    sfVertexArray *vertices;
    vector3i_t *corners[4];
    bool occluded;
    bool front_facing;
} block_face_t;

typedef struct block_s {
    block_face_t faces[6];
    vector3i_t corners[8];
    vector3i_t pos;
    float distance_to_camera;
    bool has_visible_faces;
} block_t;

block_t *block_create(vector3i_t *pos);
void block_update(game_t *game, block_t *block);
int block_render(game_t *game, block_t *block);
void block_destroy(block_t *block);

#endif /* BLOCK_H */
