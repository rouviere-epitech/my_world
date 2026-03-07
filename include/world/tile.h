/*
** EPITECH PROJECT, 2026
** world/tile.h
** File description:
** Tile structure definition
*/
#ifndef TILE_H
    #define TILE_H
    #include <SFML/Graphics.h>
    #include "world/contracts.h"
    #include "game/contracts.h"
    #define TILE_SIZE 32

typedef struct tile_s {
    sfVector3f pos;
    sfVertexArray *skeleton;
    grid_point_t *corners[4];
    int selected;
} tile_t;

tile_t *tile_create(game_t *game, int x, int y);
int tile_pos(world_t *world, int x, int y);
tile_t *tile_get(world_t *world, int x, int y);
int tile_set(world_t *world, int x, int y, tile_t *new_tile);
void tile_register_toggle_select(game_t *game, tile_t *tile);
int tile_update(grid_t *grid, tile_t *tile);
void tile_render(game_t *game, tile_t *tile);
void tile_destroy(tile_t *tile);

#endif /* TILE_H */
