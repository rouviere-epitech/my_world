/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** renderer_camera_move_down
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

void camera_move_down(game_t *game, sfEvent *event)
{
    game->renderer.camera->pos.y -= 10;
    write(1, "Camera moved down\n", 18);
}
