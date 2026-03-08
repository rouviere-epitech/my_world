/*
** EPITECH PROJECT, 2026
** renderer_camera_move_down.c
** File description:
** Function to move the camera down
*/
#include <SFML/Window/Keyboard.h>
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

int camera_move_down(game_t *game)
{
    if (!sfKeyboard_isKeyPressed(sfKeyLControl))
        return SUCCESS;
    game->renderer.camera->world_pos.z -=
        game->renderer.camera->speed * game->delta_time;
    game->renderer.camera->updated_this_frame = true;
    return SUCCESS;
}
