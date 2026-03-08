/*
** EPITECH PROJECT, 2026
** camera_move_left.c
** File description:
** Function to move the camera left
*/
#include <math.h>
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

int camera_move_left(game_t *game)
{
    camera_t *camera = game->renderer.camera;

    if (!sfKeyboard_isKeyPressed(sfKeyQ))
        return SUCCESS;
    camera->world_pos.x -= cosf(camera->angle.y) * camera->speed
        * game->delta_time;
    camera->world_pos.y -= sinf(camera->angle.y) * camera->speed
        * game->delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
