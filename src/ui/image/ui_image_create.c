/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_image_create
*/
#include <stdlib.h>
#include "ui/image.h"

static int ui_image_init_resources(ui_image_t *image, const char *path)
{
    image->texture = sfTexture_createFromFile(path, NULL);
    if (!image->texture)
        return -1;
    image->sprite = sfSprite_create();
    if (!image->sprite) {
        sfTexture_destroy(image->texture);
        return -1;
    }
    return 0;
}

static void ui_image_setup_sprite(ui_image_t *image,
    const sfVector2f *pos,
    const sfVector2f *scale)
{
    sfSprite_setTexture(image->sprite, image->texture, sfTrue);
    image->pos = *pos;
    image->scale = *scale;
    sfSprite_setPosition(image->sprite, *pos);
    sfSprite_setScale(image->sprite, *scale);
}

ui_image_t *ui_image_create(const char *path,
    const sfVector2f *pos,
    const sfVector2f *scale)
{
    ui_image_t *image = malloc(sizeof(ui_image_t));

    if (!image)
        return NULL;
    if (ui_image_init_resources(image, path) == -1) {
        free(image);
        return NULL;
    }
    ui_image_setup_sprite(image, pos, scale);
    return image;
}
