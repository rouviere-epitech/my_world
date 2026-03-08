/*
** EPITECH PROJECT, 2026
** camera_init.c
** File description:
** Function to init the camera
*/
#include "camera/camera.h"
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/block.h"

void camera_default_view(game_t *game, camera_t *camera)
{
    (void)game;
    camera->zoom = 500.0f;
    camera->pos_screen.x = WINDOW_WIDTH / 2;
    camera->pos_screen.y = WINDOW_HEIGHT / 2;
    camera->world_pos.x = DEFAULT_CAMERA_X;
    camera->world_pos.y = DEFAULT_CAMERA_Y;
    camera->world_pos.z = DEFAULT_CAMERA_Z;
    camera->angle.x = DEFAULT_CAMERA_ANGLE_X;
    camera->angle.y = DEFAULT_CAMERA_ANGLE_Y;
    camera->angle.z = 0;
    camera->sensitivity = 0.1f;
    camera->updated_this_frame = true;
    camera->speed = 0.2f;
    camera->pos.x = camera->world_pos.x * BLOCK_SIZE;
    camera->pos.y = camera->world_pos.y * BLOCK_SIZE;
    camera->pos.z = camera->world_pos.z * BLOCK_SIZE;
}

void camera_init(game_t *game, camera_t *camera)
{
    camera_register_events(game);
    camera_default_view(game, camera);
}
