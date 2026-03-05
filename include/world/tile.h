/*
** EPITECH PROJECT, 2026
** world/tile.h
** File description:
** Tile structure definition
*/
#ifndef TILE_H
    #define TILE_H
    #include "world/contracts.h"

typedef struct tile_s {
    int x;
    int y;
    int height;
    int selected;
} tile_t;

tile_t *tile_create(int x, int y);
int tile_pos(world_t *world, int x, int y);
tile_t *tile_get(world_t *world, int x, int y);
int tile_set(world_t *world, int x, int y, tile_t *new_tile);
void tile_destroy(tile_t *tile);

#endif /* TILE_H */
