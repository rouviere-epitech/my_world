/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** item_create
*/
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"
#include "registry/item.h"

static void item_free(item_t *item)
{
    if (!item)
        return;
    free(item->name);
    free(item);
}

static int item_init_name(item_t *item, const char *name)
{
    item->name = strdup(name);
    if (!item->name)
        return ERROR;
    return SUCCESS;
}

item_t *item_create(const char *dir_path, const char *name)
{
    item_t *item = calloc(1, sizeof(item_t));

    if (!item)
        return NULL;
    if (item_init_name(item, name) != SUCCESS) {
        item_free(item);
        return NULL;
    }
    if (item_load_resource(item, dir_path) != SUCCESS) {
        item_free(item);
        return NULL;
    }
    return item;
}
