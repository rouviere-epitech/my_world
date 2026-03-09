/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_image_destroy
*/
#include <stdlib.h>
#include "ui/image.h"

void ui_image_destroy(ui_image_t *image)
{
    if (!image)
        return;
    sfSprite_destroy(image->sprite);
    sfTexture_destroy(image->texture);
    free(image);
}
