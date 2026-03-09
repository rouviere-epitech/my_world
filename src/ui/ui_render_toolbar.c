/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render_toolbar
*/

#include "ui/ui.h"
#include "game/game.h"

static void draw_iso_face(sfRenderWindow *win, sfVector2f p[4], sfTexture *tex)
{
    sfVertex v[4];
    sfVector2u size = sfTexture_getSize(tex);
    sfVector2f uvs[4] = {{0, 0}, {size.x, 0}, {size.x, size.y}, {0, size.y}};
    sfRenderStates states = sfRenderStates_default();

    for (int i = 0; i < 4; i++) {
        v[i].position = p[i];
        v[i].texCoords = uvs[i];
        v[i].color = sfWhite;
    }
    states.texture = tex;
    sfRenderWindow_drawPrimitives(win, v, 4, sfQuads, &states);
}

static void draw_iso_top_face(sfRenderWindow *win, sfVector2f p[4],
    sfTexture *tex)
{
    sfVertex v[4];
    sfVector2u size = sfTexture_getSize(tex);
    sfVector2f uvs[4] = {
        {size.x / 2.f, 0.f},
        {(float)size.x, size.y / 2.f},
        {size.x / 2.f, (float)size.y},
        {0.f, size.y / 2.f}
    };
    sfRenderStates states = sfRenderStates_default();

    for (int i = 0; i < 4; i++) {
        v[i].position = p[i];
        v[i].texCoords = uvs[i];
        v[i].color = sfWhite;
    }
    states.texture = tex;
    sfRenderWindow_drawPrimitives(win, v, 4, sfQuads, &states);
}

static void build_top_face(const iso_metrics_t *m, sfVector2f top[4])
{
    top[0] = (sfVector2f){m->cx, m->icon_top};
    top[1] = (sfVector2f){m->cx + m->sw, m->icon_top + m->th};
    top[2] = (sfVector2f){m->cx, m->icon_top + 2 * m->th};
    top[3] = (sfVector2f){m->cx - m->sw, m->icon_top + m->th};
}

static void build_left_face(const iso_metrics_t *m, sfVector2f left[4])
{
    left[0] = (sfVector2f){m->cx - m->sw, m->icon_top + m->th};
    left[1] = (sfVector2f){m->cx, m->icon_top + 2 * m->th};
    left[2] = (sfVector2f){m->cx, m->icon_top + 2 * m->th + m->sh};
    left[3] = (sfVector2f){m->cx - m->sw, m->icon_top + m->th + m->sh};
}

static void build_right_face(const iso_metrics_t *m, sfVector2f right[4])
{
    right[0] = (sfVector2f){m->cx, m->icon_top + 2 * m->th};
    right[1] = (sfVector2f){m->cx + m->sw, m->icon_top + m->th};
    right[2] = (sfVector2f){m->cx + m->sw, m->icon_top + m->th + m->sh};
    right[3] = (sfVector2f){m->cx, m->icon_top + 2 * m->th + m->sh};
}

static void toolbar_render_block_item(sfRenderWindow *window, item_t *item,
    const sfVector2f *pos, const sfVector2f *size)
{
    block_texture_t *bt = &item->resource.block_texture;
    float sw = size->x / 2;
    iso_metrics_t m = {pos->x + size->x / 2,
        pos->y + (size->y - 2 * sw) / 2, sw, sw / 2, sw};
    sfVector2f top[4];
    sfVector2f left[4];
    sfVector2f right[4];

    build_top_face(&m, top);
    build_left_face(&m, left);
    build_right_face(&m, right);
    draw_iso_face(window, left, bt->left);
    draw_iso_face(window, right, bt->right);
    draw_iso_top_face(window, top, bt->top);
}

static void toolbar_render_item(sfRenderWindow *window, sfTexture *texture,
    const sfVector2f *pos, const sfVector2f *size)
{
    sfSprite *sprite = sfSprite_create();
    sfVector2u tex_size = sfTexture_getSize(texture);
    sfVector2f scale = {size->x / tex_size.x, size->y / tex_size.y};

    if (!sprite)
        return;
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setPosition(sprite, *pos);
    sfSprite_setScale(sprite, scale);
    sfRenderWindow_drawSprite(window, sprite, NULL);
    sfSprite_destroy(sprite);
}

static void draw_toolbar_slot(sfRenderWindow *window, const sfVector2f *pos,
    const sfVector2f *size, bool selected)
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

static void render_single_slot(game_t *game, int i, const sfVector2f *pos,
    const sfVector2f *size)
{
    sfRenderWindow *window = game->renderer.window;
    item_t *item = game->toolbar.slots[i];

    draw_toolbar_slot(window, pos, size, i == game->toolbar.selected);
    if (!item)
        return;
    if (item->is_block)
        toolbar_render_block_item(window, item, pos, size);
    else
        toolbar_render_item(window, item->resource.item_texture, pos, size);
}

void ui_render_toolbar(game_t *game)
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
}
