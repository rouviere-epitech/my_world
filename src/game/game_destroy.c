/*
** EPITECH PROJECT, 2026
** game_destroy.c
** File description:
** Function to destroy a game
*/
#include <stdlib.h>
#include "game/game.h"
#include "renderer/renderer.h"
#include "ui/ui.h"
#include "world/world.h"

void game_destroy(game_t *game)
{
    if (!game)
        return;
    sfClock_destroy(game->clock);
    ui_clean(&game->ui);
    world_clean(&game->world);
    renderer_clean(&game->renderer);
    array_destroy(game->event_handlers, 1);
    registry_destroy(game->registry);
    sfMusic_destroy(game->music);
    free(game);
}
