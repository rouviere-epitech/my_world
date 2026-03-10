/*
** EPITECH PROJECT, 2026
** ui_toolbar_init.c
** File description:
** Function to initialize the toolbar with items from the registry
*/
#include "game/game.h"
#include "registry/registry.h"
#include "ui/toolbar.h"

void ui_toolbar_init(game_t *game, ui_t *ui)
{
    item_t *item = NULL;

    for (int i = 0; i < 9; i++) {
        if (i < game->registry->items->count) {
            item = game->registry->items->data[i];
            ui->toolbar.slots[i] = item;
            continue;
        }
        ui->toolbar.slots[i] = NULL;
    }
    ui->toolbar.selected = 0;
    ui->toolbar.text = sfText_create();
    sfText_setFont(ui->toolbar.text, ui->font);
    ui_toolbar_register_move(game);
}
