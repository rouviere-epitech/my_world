/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render_image
*/
#include "game/game.h"
#include "ui/image.h"

void ui_image_render(game_t *game, ui_image_t *image)
{
    sfRenderWindow *window = game->renderer.window;
    sfVector2u window_size;
    sfFloatRect image_bounds;
    sfVector2f image_pos;

    if (!image || !image->texture)
        return;
    sfSprite_setTexture(image->sprite, image->texture, sfTrue);
    window_size = sfRenderWindow_getSize(window);
    image_bounds = sfSprite_getGlobalBounds(image->sprite);
    image_pos.x = (float)window_size.x - image_bounds.width - 100;
    image_pos.y = (float)window_size.y - image_bounds.height + 200;
    sfSprite_setPosition(image->sprite, image_pos);
    sfRenderWindow_drawSprite(window, image->sprite, NULL);
}
