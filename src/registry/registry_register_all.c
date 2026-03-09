/*
** EPITECH PROJECT, 2026
** registry_register_all.c
** File description:
** Function to register all items in the registry
*/
#define _DEFAULT_SOURCE
#include <dirent.h>
#include <stdio.h>
#include "main.h"
#include "registry/item.h"
#include "registry/registry.h"
#include <string.h>

static int handle_item_dir(registry_t *registry, struct dirent *entry)
{
    char *item_name = entry->d_name;
    char item_path[256];
    item_t *item = NULL;

    snprintf(item_path, sizeof(item_path), "assets/items/%s", item_name);
    item = item_create(item_path, item_name);
    if (!item)
        return ERROR;
    if (array_push(registry->items, item) == ERROR) {
        item_destroy(item);
        return ERROR;
    }
    return SUCCESS;
}

int registry_register_all(registry_t *registry)
{
    DIR *dir = opendir("assets/items");
    struct dirent *entry = NULL;

    if (!dir)
        return ERROR;
    entry = readdir(dir);
    while (entry != NULL) {
        if (strcmp(entry->d_name, ".") != 0 &&
            strcmp(entry->d_name, "..") != 0 &&
            entry->d_type == DT_DIR &&
            handle_item_dir(registry, entry) == ERROR) {
            closedir(dir);
            return ERROR;
        }
        entry = readdir(dir);
    }
    closedir(dir);
    return SUCCESS;
}
