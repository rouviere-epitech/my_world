/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render_hand
*/

#include "ui/ui.h"
#include "game/game.h"

static void render_hand_content(game_t *game, item_t *item)
{
    sfVector2u window_size = sfRenderWindow_getSize(game->renderer.window);
    sfVector2f size = {120, 120};
    sfVector2f item_size = {500, 500};
    sfVector2f pos = {
        (float)window_size.x - size.x - 20,
        (float)window_size.y - size.y - 20
    };
    sfVector2f item_pos = {
        (float)window_size.x - item_size.x - 50,
        (float)window_size.y - item_size.y + 200
    };

    if (item->is_block)
        toolbar_render_block_item(game->renderer.window, item, &item_pos,
            &item_size);
    else
        toolbar_render_item(game->renderer.window,
            item->resource.item_texture, &pos, &size);
}

void ui_render_hand(game_t *game, ui_image_t *hand)
{
    item_t *item = game->toolbar.slots[game->toolbar.selected];

    if (!item) {
        ui_render_image(game, hand);
        return;
    }
    render_hand_content(game, item);
}
