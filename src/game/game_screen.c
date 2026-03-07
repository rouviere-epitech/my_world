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

static void game_loop(game_t *game)
{
    sfEvent event;
    sfRenderWindow *window = game->renderer.window;

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            handle_event(window, event);
        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_display(window);
    }
}

int game_screen(void)
{
    game_t *game = game_create(100);

    game_loop(game);
    game_destroy(game);
    return SUCCESS;
}
