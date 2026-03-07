/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** game_functions
*/

#include "event_handler/event_handler.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

static void game_start_loop(game_t *game)
{
    sfEvent event;
    sfRenderWindow *window = game->renderer.window;

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            handle_event(window, event, game);
        sfRenderWindow_clear(window, sfBlack);
        world_update(game, &game->world);
        world_render(game, &game->world);
        sfRenderWindow_display(window);
    }
}

int game_start(void)
{
    game_t *game = game_create(10);

    game_start_loop(game);
    game_destroy(game);
    return SUCCESS;
}
