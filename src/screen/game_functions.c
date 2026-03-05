/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/

#include "my.h"

static void game(sfRenderWindow *window)
{
    sfEvent event;
    sfVector2f **map = map_test();

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            handle_event(window, event);
        sfRenderWindow_clear(window, sfBlack);
        draw_map(window, map);
        sfRenderWindow_display(window);
    }
    free_vector(map);
}

int game_screen(void)
{
    sfVideoMode mode = {1920, 1080, 32};
    sfRenderWindow *window = sfRenderWindow_create(mode, "my_world",
        sfResize | sfClose, NULL);

    game(window);
    sfRenderWindow_destroy(window);
    return 0;
}
