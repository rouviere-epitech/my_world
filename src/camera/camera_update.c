/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_rotate_down
*/
#include <SFML/Window/Event.h>
#include <math.h>
#include <unistd.h>
#include "camera/camera.h"
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/block.h"

static void camera_handle_moves(game_t *game, camera_t *camera)
{
    camera_move_back(game);
    camera_move_front(game);
    camera_move_left(game);
    camera_move_right(game);
    camera_move_up(game);
    camera_move_down(game);
    camera->pos.x = camera->world_pos.x * BLOCK_SIZE;
    camera->pos.y = camera->world_pos.y * BLOCK_SIZE;
    camera->pos.z = camera->world_pos.z * BLOCK_SIZE;
}

static void normalize_angle(float *angle)
{
    while (*angle > M_PI)
        *angle -= 2.f * M_PI;
    while (*angle < -M_PI)
        *angle += 2.f * M_PI;
}

void camera_update(game_t *game)
{
    sfRenderWindow *window = game->renderer.window;
    camera_t *camera = game->renderer.camera;
    sfVector2i pos = sfMouse_getPositionRenderWindow(window);
    float dx = (float)(pos.x - camera->pos_screen.x);
    float dy = (float)(pos.y - camera->pos_screen.y);

    if (dx != 0 || dy != 0) {
        game->renderer.camera->angle.y +=
            -dx * camera->sensitivity * game->delta_time;
        game->renderer.camera->angle.x -=
            dy * camera->sensitivity * game->delta_time;
        if (camera->angle.x > 1.5f)
            camera->angle.x = 1.5f;
        if (camera->angle.x < -1.5f)
            camera->angle.x = -1.5f;
        normalize_angle(&camera->angle.y);
        sfMouse_setPositionRenderWindow(camera->pos_screen, window);
        camera->updated_this_frame = true;
    }
    camera_handle_moves(game, camera);
}
