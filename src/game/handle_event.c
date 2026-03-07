/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** handle_event
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

void handle_event(sfRenderWindow *window, sfEvent event, game_t *game)
{
    if (event.type == sfEvtClosed)
        sfRenderWindow_close(window);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)
        sfRenderWindow_close(window);
    if (event.type == sfEvtMouseWheelScrolled) {
        if (event.mouseWheelScroll.delta > 0)
            camera_zoom_in(game, &event);
        else
            camera_zoom_out(game, &event);
    }
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyRight)
        camera_move_right(game, &event);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyLeft)
        camera_move_left(game, &event);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyUp)
        camera_move_up(game, &event);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyDown)
        camera_move_down(game, &event);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace)
        camera_reset_view(game, &event);
}