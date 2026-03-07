/*
** EPITECH PROJECT, 2026
** game_start.c
** File description:
** Function to start the game loop
*/
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

static void game_start_loop(game_t *game)
{
    sfEvent event;
    sfRenderWindow *window = game->renderer.window;

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            game_on_event(game, &event);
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
