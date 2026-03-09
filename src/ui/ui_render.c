/*
** EPITECH PROJECT, 2026
** ui_render.c
** File description:
** Functions to render the UI elements on the screen each frame
*/
#include "game/game.h"
#include "ui/crosshair.h"
#include "ui/toolbar.h"
#include "ui/ui.h"

void ui_render(game_t *game, ui_t *ui)
{
    ui_crosshair_render(game, &ui->crosshair);
    ui_hand_render(game);
    ui_toolbar_render(game);
}
