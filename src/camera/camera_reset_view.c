/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** renderer_reset_view
*/

#include "renderer/renderer.h"
#include "game/game.h"
#include <unistd.h>

void camera_reset_view(game_t *game, sfEvent *event)
{
    camera_init(game, &game->camera);
    write(1, "Camera reset\n", 13);
}
