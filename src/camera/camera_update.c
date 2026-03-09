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

static void camera_handle_input(camera_t *camera)
{
    camera->velocity.x = 0.0f;
    camera->velocity.y = 0.0f;
    camera_move_back(camera);
    camera_move_front(camera);
    camera_move_left(camera);
    camera_move_right(camera);
    camera_jump(camera);
}

static void normalize_angle(float *angle)
{
    while (*angle > M_PI)
        *angle -= 2.f * M_PI;
    while (*angle < -M_PI)
        *angle += 2.f * M_PI;
}

static void camera_handle_mouse(game_t *game, camera_t *camera)
{
    sfRenderWindow *window = game->renderer.window;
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
}

void camera_update(game_t *game)
{
    camera_t *camera = game->renderer.camera;

    camera_handle_mouse(game, camera);
    camera_handle_input(camera);
    camera_apply_physics(camera, game->delta_time);
    camera->updated_this_frame = true;
}
