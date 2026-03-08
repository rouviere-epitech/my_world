/*
** EPITECH PROJECT, 2026
** camera_move_back.c
** File description:
** Function to move the camera back
*/
#include <SFML/Window/Event.h>
#include <math.h>
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

int camera_move_back(game_t *game)
{
    camera_t *camera = game->renderer.camera;

    if (!sfKeyboard_isKeyPressed(sfKeyS))
        return SUCCESS;
    camera->world_pos.x += sinf(camera->angle.y) * camera->speed
        * game->delta_time;
    camera->world_pos.y -= cosf(camera->angle.y) * camera->speed
        * game->delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
