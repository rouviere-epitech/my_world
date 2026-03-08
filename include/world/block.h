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
    #define BLOCK_SIZE 32

typedef struct block_s {
    sfVertexArray *faces[6];
    vector3i_t pos;
} block_t;

block_t *block_create(vector3i_t pos);
void block_update(game_t *game, block_t *block);
int block_render(game_t *game, block_t *block);
void block_destroy(block_t *block);

#endif /* BLOCK_H */
