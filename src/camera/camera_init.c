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
    (void)game;
    camera->zoom = 500.0f;
    camera->pos_screen.x = WINDOW_WIDTH / 2;
    camera->pos_screen.y = WINDOW_HEIGHT / 2;
    camera->pos.x = 0;
    camera->pos.y = 0;
    camera->pos.z = 2;
    camera->angle.x = 0;
    camera->angle.y = 0;
    camera->angle.z = 0;
    camera->sensitivity = 0.1f;
    camera->updated_this_frame = true;
    camera->speed = 10.0f;
}

void camera_init(game_t *game, camera_t *camera)
{
    camera_register_events(game);
    camera_default_view(game, camera);
}
