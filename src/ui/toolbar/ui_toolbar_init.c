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
    int index = 0;

    for (int i = 0; i < 9; i++)
        ui->toolbar.slots[i] = NULL;
    ui->toolbar.selected = 0;
    for (int i = 0; i < game->registry->items->count; i++) {
        item = game->registry->items->data[i];
        if (item->is_block) {
            ui->toolbar.slots[index] = item;
            index++;
        }
    }
    ui_toolbar_register_move(game);
}
