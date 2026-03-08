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
    #include "world/contracts.h"
    #include "game/contracts.h"

typedef struct world_s {
    int size_x;
    int size_y;
    array_t *chunks;
} world_t;

int world_init(game_t *game, int size);
void world_update(game_t *game, world_t *world);
void world_render(game_t *game, world_t *world);
void world_clean(world_t *world);
void world_register_raise_selected_tiles(game_t *game);
void world_register_lower_selected_tiles(game_t *game);

#endif /* WORLD_H */
