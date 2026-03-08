/*
** EPITECH PROJECT, 2026
** camera_move_up.c
** File description:
** Function to move the camera up
*/
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

int camera_move_up(game_t *game)
{
    if (!sfKeyboard_isKeyPressed(sfKeySpace))
        return SUCCESS;
    game->renderer.camera->world_pos.z +=
        game->renderer.camera->speed * game->delta_time;
    game->renderer.camera->updated_this_frame = true;
    return SUCCESS;
}
