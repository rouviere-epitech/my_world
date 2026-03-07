/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** game_functions
*/

#include "renderer/renderer.h"
#include "event_handler/event_handler.h"
#include "game/game.h"
#include "main.h"

static void game_loop(sfRenderWindow *window, game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            handle_event(window, event);
        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_display(window);
    }
    game_destroy(game);
}

int game_screen(void)
{
    sfVideoMode mode = {1920, 1080, 32};
    game_t *game = game_create(100);
    sfRenderWindow *window = sfRenderWindow_create(mode, "my_world",
        sfResize | sfClose, NULL);

    game_loop(window, game);
    sfRenderWindow_destroy(window);
    return SUCCESS;
}
