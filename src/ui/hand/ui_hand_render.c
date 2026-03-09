/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render_hand
*/
#include "game/game.h"
#include "ui/image.h"
#include "ui/toolbar.h"
#include "ui/ui.h"

static void render_hand_content(game_t *game, item_t *item)
{
    sfVector2u window_size = sfRenderWindow_getSize(game->renderer.window);
    sfVector2f item_size = {500, 500};
    sfVector2f item_pos = {(float)window_size.x - item_size.x - 50,
        (float)window_size.y - item_size.y + 200};

    ui_toolbar_render_item(game->renderer.window, item, &item_pos, &item_size);
}

void ui_hand_render(game_t *game)
{
    ui_t *ui = &game->ui;
    item_t *item = ui->toolbar.slots[ui->toolbar.selected];

    if (!item) {
        ui_image_render(game, ui->hand);
        return;
    }
    render_hand_content(game, item);
}
