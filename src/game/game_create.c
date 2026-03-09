/*
** EPITECH PROJECT, 2026
** game_create.c
** File description:
** Function to create a game
*/
#include <stdlib.h>
#include "array.h"
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"
#include "ui/ui.h"
#include "world/world.h"

static void init_default_toolbar(game_t *game)
{
    for (int i = 0; i < 9; i++)
        game->toolbar.slots[i] = NULL;
    game->toolbar.selected = 2;
    game->toolbar.slots[0] = registry_get_item(game->registry, "stone");
    game->toolbar.slots[1] = registry_get_item(game->registry, "grass");
}

static int game_create_init(game_t *game, int size)
{
    game->event_handlers =
        array_create((array_element_destroy_t)event_handler_destroy);
    if (!game->event_handlers)
        return ERROR;
    game->registry = registry_create();
    if (!game->registry)
        return ERROR;
    init_default_toolbar(game);
    if (world_init(game, size) == ERROR)
        return ERROR;
    camera_init(game, &game->camera);
    if (renderer_init(&game->renderer, &game->camera) == ERROR)
        return ERROR;
    game_register_window_close(game);
    ui_move_toolbar(game);
    game->clock = sfClock_create();
    if (!game->clock)
        return ERROR;
    return SUCCESS;
}

game_t *game_create(int size)
{
    game_t *game = malloc(sizeof(game_t));

    if (!game)
        return NULL;
    if (game_create_init(game, size) == ERROR) {
        game_destroy(game);
        return NULL;
    }
    return game;
}
