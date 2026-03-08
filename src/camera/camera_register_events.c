/*
** EPITECH PROJECT, 2026
** camera_register_events.c
** File description:
** Function to register camera movement events
*/
#include "camera/camera.h"
#include "game/game.h"

void camera_register_events(game_t *game)
{
    camera_register_reset_view(game);
    camera_register_move_down(game);
    camera_register_move_up(game);
    camera_register_move_left(game);
    camera_register_move_right(game);
    camera_register_move_front(game);
    camera_register_move_back(game);
    camera_register_zoom(game);
}
