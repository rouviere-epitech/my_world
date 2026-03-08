/*
** EPITECH PROJECT, 2026
** world/block.h
** File description:
** Block structure definition
*/
#ifndef BLOCK_H
    #define BLOCK_H
    #include <SFML/Graphics.h>
    #define BLOCK_SIZE 32

typedef struct block_s {
    sfVector3f pos;
    sfVertexArray *faces[6];
} block_t;

block_t *block_create(sfVector3f pos);
void block_destroy(block_t *block);

#endif /* BLOCK_H */
