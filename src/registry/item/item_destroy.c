/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** item_destroy
*/

#include "registry/item.h"
#include <stdlib.h>

void item_destroy(item_t *item)
{
    if (!item)
        return;
    free(item->name);
    free(item);
}
