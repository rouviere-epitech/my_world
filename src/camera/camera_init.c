/*
** EPITECH PROJECT, 2026
** camera_init.c
** File description:
** Function to init the camera
*/
#include "camera/camera.h"
#include "game/game.h"
#include "renderer/renderer.h"

void camera_default_view(game_t *game, camera_t *camera)
{
    camera->pos_screen.x = WINDOW_WIDTH / 2;
    camera->pos_screen.y = WINDOW_HEIGHT / 2;
    camera->pos.x = DEFAULT_CAMERA_X + camera->pos_screen.x;
    camera->pos.y = DEFAULT_CAMERA_Y + camera->pos_screen.y;
    camera->angle.x = DEFAULT_CAMERA_ANGLE_X;
    camera->angle.y = DEFAULT_CAMERA_ANGLE_Y;
}

void camera_init(game_t *game, camera_t *camera)
{
    camera_register_events(game);
    camera_default_view(game, camera);
}
