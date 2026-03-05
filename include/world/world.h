/*
** EPITECH PROJECT, 2026
** world/world.h
** File description:
** World structure definition
*/
#ifndef WORLD_H
    #define WORLD_H
    #include "world/contracts.h"

typedef struct world_s {
    int size_x;
    int size_y;
    tile_t **tiles;
} world_t;

int world_init(world_t *world, int size);
void world_clean(world_t *world);

#endif /* WORLD_H */
