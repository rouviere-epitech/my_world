/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** item_create
*/

#include "registry/item.h"
#include <stdlib.h>

item_t *item_create(const char *path, const char *name)
{
    item_t *item = malloc(sizeof(item_t));

    if (!item)
        return NULL;
    item->name = NULL;
    return item;
}
