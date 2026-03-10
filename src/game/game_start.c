/*
** EPITECH PROJECT, 2026
** game_start.c
** File description:
** Function to start the game loop
*/
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"
#include "ui/ui.h"

static void game_start_loop(game_t *game)
{
    sfEvent event;
    sfRenderWindow *window = game->renderer.window;
    camera_t *camera = game->renderer.camera;

    sfClock_restart(game->clock);
    while (sfRenderWindow_isOpen(window)) {
        camera->updated_this_frame = false;
        game->delta_time =
            sfClock_restart(game->clock).microseconds / 1000000.0f;
        while (sfRenderWindow_pollEvent(window, &event))
            game_on_event(game, &event);
        camera_update(game);
        if (camera->updated_this_frame) {
            sfRenderWindow_clear(window, (sfColor){120, 167, 210, 255});
            world_update(game, &game->world);
            world_render(game, &game->world);
            ui_render(game, &game->ui);
            sfRenderWindow_display(window);
        }
    }
}

int game_start(char *map)
{
    game_t *game = game_create(map);

    game_start_loop(game);
    game_destroy(game);
    return SUCCESS;
}
