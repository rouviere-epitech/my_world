/*
** EPITECH PROJECT, 2026
** game.h
** File description:
** Game structure and related fucntion declarations
*/

#ifndef GAME_H
    #define GAME_H
    #include "camera/camera.h"
    #include "game/contracts.h"
    #include "renderer/renderer.h"
    #include "world/world.h"

typedef struct game_s {
    world_t world;
    camera_t camera;
    renderer_t renderer;
} game_t;

game_t *game_create(int size);
void game_destroy(game_t *game);
int game_screen(void);

#endif /* GAME_H */
