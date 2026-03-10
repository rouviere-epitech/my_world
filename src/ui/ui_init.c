/*
** EPITECH PROJECT, 2026
** ui_init.c
** File description:
** Functions to initialize UI elements like the crosshair and toolbar
*/
#include "game/game.h"
#include "main.h"
#include "ui/crosshair.h"
#include "ui/image.h"
#include "ui/ui.h"

int ui_init(game_t *game, ui_t *ui)
{
    sfVector2f hand_pos = {1920, 1180};
    sfVector2f hand_scale = {1.2, 1.2};

    ui->font = sfFont_createFromFile("assets/arial.ttf");
    ui->hand = ui_image_create("assets/hand.png", &hand_pos, &hand_scale);
    ui_crosshair_init(&ui->crosshair);
    ui_toolbar_init(game, ui);
    return SUCCESS;
}
