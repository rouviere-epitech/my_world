/*
** EPITECH PROJECT, 2026
** game.h
** File description:
** Game structure and related fucntion declarations
*/

#ifndef GAME_H
#define GAME_H
#include "array.h"
#include "camera/camera.h"
#include "event_handler/event_handler.h"
#include "game/contracts.h"
#include "renderer/renderer.h"
#include "world/world.h"

typedef struct game_s {
    world_t world;
    camera_t camera;
    renderer_t renderer;
    array_t *event_handlers;
} game_t;

game_t *game_create(int size);
int game_start(void);

int game_add_general_event_handler(game_t *game,
    sfEventType event_type,
    handle_general_t handle_general);

void game_destroy(game_t *game);

#endif /* GAME_H */
