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
    #define CHUNK_SIZE 16
    #define CHUNK_HEIGHT 256

typedef struct chunk_s {
    array_t *blocks;
    sfVector2i pos;
} chunk_t;

chunk_t *chunk_create(sfVector2i pos);

#endif /* CHUNK_H */
