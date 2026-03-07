/*
** EPITECH PROJECT, 2026
** game_create.c
** File description:
** Function to create a game
*/
#include <stdlib.h>
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"
#include "world/world.h"

game_t *game_create(int size)
{
    game_t *game = malloc(sizeof(game_t));

    if (!game)
        return NULL;
    if (world_init(&game->world, size) == ERROR) {
        game_destroy(game);
        return NULL;
    }
    camera_init(game, &game->camera);
    if (renderer_init(&game->renderer, &game->camera) == ERROR) {
        game_destroy(game);
        return NULL;
    }
    return game;
}
