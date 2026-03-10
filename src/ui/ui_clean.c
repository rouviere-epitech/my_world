/*
** EPITECH PROJECT, 2026
** ui_destroy.c
** File description:
** Functions to clean up and free UI resources when the game is closed
*/
#include "ui/crosshair.h"
#include "ui/image.h"
#include "ui/ui.h"

void ui_clean(ui_t *ui)
{
    sfText_destroy(ui->toolbar.text);
    if (ui->font)
        sfFont_destroy(ui->font);
    if (ui->hand) {
        ui_image_destroy(ui->hand);
        ui->hand = NULL;
    }
    ui_crosshair_clean(&ui->crosshair);
}
