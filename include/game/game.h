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
    #include "registry/registry.h"
    #include "ui/ui.h"
    #include "sounds/sounds.h"

typedef struct game_s {
    world_t world;
    camera_t camera;
    renderer_t renderer;
    array_t *event_handlers;
    sfClock *clock;
    float delta_time;
    registry_t *registry;
    ui_t ui;
    sfMusic *music;
} game_t;

game_t *game_create(char *map);
int game_start(char *map);

int game_on_event(game_t *game, sfEvent *event);
int game_add_event_handler(game_t *game, event_handler_t *handler);
void game_register_window_close(game_t *game);

void game_destroy(game_t *game);

#endif /* GAME_H */
