/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_move_right
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

void camera_move_right(game_t *game, sfEvent *event)
{
    game->renderer.camera->pos.x -= 10;
    write(1, "Camera moved right\n", 19);
}
