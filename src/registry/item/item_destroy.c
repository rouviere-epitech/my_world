/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** item_destroy
*/

#include "registry/item.h"
#include <stdlib.h>

void free_block_texture(block_texture_t *bt)
{
    if (bt->bottom && bt->bottom != bt->top)
        sfTexture_destroy(bt->bottom);
    if (bt->front && bt->front != bt->back)
        sfTexture_destroy(bt->front);
    if (bt->back && bt->back != bt->left)
        sfTexture_destroy(bt->back);
    if (bt->left && bt->left != bt->right)
        sfTexture_destroy(bt->left);
    if (bt->right && bt->right != bt->top)
        sfTexture_destroy(bt->right);
    if (bt->top)
        sfTexture_destroy(bt->top);
}

void item_destroy(item_t *item)
{
    if (!item)
        return;
    if (item->is_block)
        free_block_texture(&item->resource.block_texture);
    else if (item->resource.item_texture)
        sfTexture_destroy(item->resource.item_texture);
    free(item->name);
    free(item);
}
