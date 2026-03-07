/*
** EPITECH PROJECT, 2026
** camera_init.c
** File description:
** Function to init the camera
*/
#include "camera/camera.h"
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/tile.h"

void camera_default_view(game_t *game, camera_t *camera)
{
    camera->pos.x = DEFAULT_CAMERA_X + WINDOW_WIDTH / 2;
    camera->pos.y = DEFAULT_CAMERA_Y + WINDOW_HEIGHT / 2 -
                    (TILE_SIZE * game->world.size_y) / 2;
    camera->angle.x = DEFAULT_CAMERA_ANGLE_X;
    camera->angle.y = DEFAULT_CAMERA_ANGLE_Y;
    camera->zoom = DEFAULT_CAMERA_ZOOM;
}

void camera_init(game_t *game, camera_t *camera)
{
    camera_register_events(game);
    camera_default_view(game, camera);
}