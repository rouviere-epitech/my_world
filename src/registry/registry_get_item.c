/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** registry_get_item
*/

#include "registry/registry.h"
#include "registry/item.h"
#include <string.h>

item_t *registry_get_item(registry_t *registry, const char *name)
{
    item_t *item = NULL;

    for (int i = 0; i < registry->items->count; i++) {
        item = registry->items->data[i];
        if (strcmp(item->name, name) == 0)
            return item;
    }
    return NULL;
}
