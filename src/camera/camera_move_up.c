/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_move_up
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

void camera_move_up(game_t *game, sfEvent *event)
{
    game->renderer.camera->pos.y += 10;
    write(1, "Camera moved up\n", 16);
}
