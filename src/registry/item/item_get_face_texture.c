/*
** EPITECH PROJECT, 2026
** item_get_face_texture.c
** File description:
** Function to get the texture for a specific face of an item
*/
#include "registry/item.h"
#include "world/block.h"

sfTexture *item_get_face_texture(item_t *item, face_type_t face)
{
    if (!item || !item->is_block)
        return NULL;
    switch (face) {
        case FACE_BOTTOM:
            return item->resource.block_texture.bottom;
        case FACE_TOP:
            return item->resource.block_texture.top;
        case FACE_FRONT:
            return item->resource.block_texture.front;
        case FACE_BACK:
            return item->resource.block_texture.back;
        case FACE_LEFT:
            return item->resource.block_texture.left;
        case FACE_RIGHT:
            return item->resource.block_texture.right;
        default:
            return NULL;
    }
}
