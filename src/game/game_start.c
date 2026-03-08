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
    ui_element_t *raise_button = ui_create_place_button();

    sfClock_restart(game->clock);
    while (sfRenderWindow_isOpen(window)) {
        camera->updated_this_frame = false;
        game->delta_time =
            sfClock_restart(game->clock).microseconds / 1000000.0f;
        while (sfRenderWindow_pollEvent(window, &event))
            game_on_event(game, &event);
        camera_update(game);
        if (camera->updated_this_frame) {
            sfRenderWindow_clear(window, sfWhite);
            world_update(game, &game->world);
            world_render(game, &game->world);
            ui_render(game, raise_button);
            sfRenderWindow_display(window);
        }
    }
}

int game_start(void)
{
    game_t *game = game_create(10);

    game_start_loop(game);
    game_destroy(game);
    return SUCCESS;
}
