/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render
*/

#include "ui/ui.h"
#include "game/game.h"

static void ui_setup_button(ui_element_t *element,
    sfRectangleShape *button_shape, sfText *button_text, sfFont *font)
{
    sfFloatRect text_rect;
    float text_x;
    float text_y;

    sfRectangleShape_setPosition(button_shape, element->pos);
    sfRectangleShape_setSize(button_shape, element->size);
    sfRectangleShape_setFillColor(button_shape, sfBlue);
    sfText_setString(button_text, element->text);
    sfText_setFont(button_text, font);
    sfText_setCharacterSize(button_text, 24);
    text_rect = sfText_getLocalBounds(button_text);
    text_x = element->pos.x + (element->size.x - text_rect.width) / 2
        - text_rect.left;
    text_y = element->pos.y + (element->size.y - text_rect.height) / 2
        - text_rect.top;
    sfText_setPosition(button_text, (sfVector2f){text_x, text_y});
}

void ui_render(game_t *game, ui_element_t *element)
{
    sfRenderWindow *window = game->renderer.window;
    sfRectangleShape *button_shape = sfRectangleShape_create();
    sfText *button_text = sfText_create();
    sfFont *font = sfFont_createFromFile("assets/arial.ttf");

    if (!button_shape || !button_text || !font)
        return;
    ui_setup_button(element, button_shape, button_text, font);
    sfRenderWindow_drawRectangleShape(window, button_shape, NULL);
    sfRenderWindow_drawText(window, button_text, NULL);
    sfRectangleShape_destroy(button_shape);
    sfText_destroy(button_text);
    sfFont_destroy(font);
}
