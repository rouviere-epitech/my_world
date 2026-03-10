/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render_toolbar
*/
#include <SFML/Graphics.h>
#include "game/game.h"
#include "ui/ui.h"

static void draw_toolbar_slot(sfRenderWindow *window,
    const sfVector2f *pos,
    const sfVector2f *size,
    bool selected)
{
    sfRectangleShape *slot = sfRectangleShape_create();

    if (!slot)
        return;
    sfRectangleShape_setPosition(slot, *pos);
    sfRectangleShape_setSize(slot, *size);
    sfRectangleShape_setFillColor(slot, (sfColor){20, 20, 20, 120});
    sfRectangleShape_setOutlineThickness(slot, 2.f);
    if (selected)
        sfRectangleShape_setOutlineColor(slot, (sfColor){255, 210, 80, 255});
    else
        sfRectangleShape_setOutlineColor(slot, (sfColor){220, 220, 220, 220});
    sfRenderWindow_drawRectangleShape(window, slot, NULL);
    sfRectangleShape_destroy(slot);
}

static void render_single_slot(game_t *game,
    int i,
    const sfVector2f *pos,
    const sfVector2f *size)
{
    sfRenderWindow *window = game->renderer.window;
    item_t *item = game->ui.toolbar.slots[i];

    draw_toolbar_slot(window, pos, size, i == game->ui.toolbar.selected);
    if (!item)
        return;
    ui_toolbar_render_item(window, item, pos, size);
}

static void ui_toolbar_render_text(game_t *game, ui_t *ui, char *name)
{
    sfText *text = ui->toolbar.text;
    sfFont *font = ui->font;
    sfVector2f pos = {0, 0};
    sfFloatRect bounds;

    if (!text || !font)
        return;
    sfText_setString(text, name);
    sfText_setCharacterSize(text, 14);
    bounds = sfText_getLocalBounds(text);
    pos.x = (1920 - bounds.width) / 2.f - bounds.left;
    pos.y = 1080 - 80.f - bounds.height / 2.f - bounds.top;
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(game->renderer.window, text, NULL);
}

void ui_toolbar_render(game_t *game)
{
    sfRenderWindow *window = game->renderer.window;
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfVector2f size = {56, 56};
    sfVector2f pos;
    float gap = 12.f;
    float total_width = size.x * 9 + gap * 8;
    float start_x = ((float)window_size.x - total_width) / 2.f;
    float y = (float)window_size.y - size.y - 8.f;

    for (int i = 0; i < 9; i++) {
        pos = (sfVector2f){start_x + i * (size.x + gap), y};
        render_single_slot(game, i, &pos, &size);
    }
    if (game->ui.toolbar.slots[game->ui.toolbar.selected])
        ui_toolbar_render_text(game,
            &game->ui,
            game->ui.toolbar.slots[game->ui.toolbar.selected]->name);
}
