/*
** EPITECH PROJECT, 2026
** camera_init.c
** File description:
** Function to init the camera
*/
#include "camera/camera.h"
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/chunk.h"

void camera_default_view(game_t *game, camera_t *camera)
{
    (void)game;
    camera->zoom = 500.0f;
    camera->pos_screen.x = WINDOW_WIDTH / 2;
    camera->pos_screen.y = WINDOW_HEIGHT / 2;
    camera->pos.x = DEFAULT_CAMERA_X + (CHUNK_SIZE / 2.0f);
    camera->pos.y = DEFAULT_CAMERA_Y - 30.0f;
    camera->pos.z = 40.0f;
    camera->angle.x = DEFAULT_CAMERA_ANGLE_X;
    camera->angle.y = DEFAULT_CAMERA_ANGLE_Y;
    camera->angle.z = 0;
    camera->sensitivity = 0.002f;
    camera->updated_this_frame = true;
    camera->speed = 10.0f;
}

void camera_init(game_t *game, camera_t *camera)
{
    camera_register_events(game);
    camera_default_view(game, camera);
}
