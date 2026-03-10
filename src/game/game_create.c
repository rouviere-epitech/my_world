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

static int game_create_init(game_t *game, char *map)
{
    game->event_handlers =
        array_create((array_element_destroy_t)event_handler_destroy);
    if (!game->event_handlers)
        return ERROR;
    game->registry = registry_create();
    if (!game->registry)
        return ERROR;
    if (ui_init(game, &game->ui) == ERROR)
        return ERROR;
    if (world_init(game, map) == ERROR)
        return ERROR;
    camera_init(game, &game->camera);
    if (renderer_init(&game->renderer, &game->camera) == ERROR)
        return ERROR;
    game_register_window_close(game);
    game->clock = sfClock_create();
    game->music = sounds_playing_music();
    if (!game->clock || !game->music)
        return ERROR;
    return SUCCESS;
}

game_t *game_create(char *map)
{
    game_t *game = malloc(sizeof(game_t));

    if (!game)
        return NULL;
    if (map == NULL)
        map = "default";
    if (game_create_init(game, map) == ERROR) {
        game_destroy(game);
        return NULL;
    }
    return game;
}
