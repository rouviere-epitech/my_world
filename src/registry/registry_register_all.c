/*
** EPITECH PROJECT, 2026
** registry_register_all.c
** File description:
** Function to register all items in the registry
*/
#define _DEFAULT_SOURCE
#include <dirent.h>
#include <stdbool.h>
#include <stdio.h>
#include "main.h"
#include "registry/item.h"
#include "registry/registry.h"
#include <string.h>

static void handle_item_dir(registry_t *registry, struct dirent *entry)
{
    char *item_name = entry->d_name;
    char item_path[256];
    item_t *item = NULL;

    snprintf(item_path, sizeof(item_path), "assets/items/%s", item_name);
    item = item_create(item_path, item_name);
    if (!item) {
        fprintf(stderr, "Warning: failed to load item '%s', skipping.\n",
            item_name);
        return;
    }
    if (array_push(registry->items, item) == ERROR)
        item_destroy(item);
}

static bool is_item_dir(const struct dirent *entry)
{
    return strcmp(entry->d_name, ".") != 0 &&
        strcmp(entry->d_name, "..") != 0 &&
        entry->d_type == DT_DIR;
}

int registry_register_all(registry_t *registry)
{
    DIR *dir = opendir("assets/items");
    struct dirent *entry = NULL;

    if (!dir)
        return ERROR;
    entry = readdir(dir);
    while (entry != NULL) {
        if (is_item_dir(entry))
            handle_item_dir(registry, entry);
        entry = readdir(dir);
    }
    closedir(dir);
    return SUCCESS;
}
