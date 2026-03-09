/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** item_create
*/
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "main.h"
#include "registry/item.h"

static sfTexture *load_texture(const char *dir_path, const char *filename)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/%s", dir_path, filename);
    return sfTexture_createFromFile(path, NULL);
}

static int load_block_side_texture(block_texture_t *bt, const char *dir_path)
{
    sfTexture *texture = load_texture(dir_path, "side.png");

    if (texture) {
        bt->front = texture;
        bt->back = texture;
        bt->left = texture;
        bt->right = texture;
        return SUCCESS;
    }
    bt->front = load_texture(dir_path, "front.png");
    bt->back = load_texture(dir_path, "back.png");
    bt->left = load_texture(dir_path, "left.png");
    bt->right = load_texture(dir_path, "right.png");
    if (!bt->front || !bt->back || !bt->left || !bt->right) {
        if (bt->front)
            sfTexture_destroy(bt->front);
        if (bt->back)
            sfTexture_destroy(bt->back);
        if (bt->left)
            sfTexture_destroy(bt->left);
        if (bt->right)
            sfTexture_destroy(bt->right);
        return ERROR;
    }
    return SUCCESS;
}

static int load_block_texture(block_texture_t *bt, const char *dir_path)
{
    sfTexture *texture = load_texture(dir_path, "face.png");

    if (texture) {
        bt->top = texture;
        bt->bottom = texture;
        bt->front = texture;
        bt->back = texture;
        bt->left = texture;
        bt->right = texture;
        return SUCCESS;
    }
    bt->top = load_texture(dir_path, "top.png");
    bt->bottom = load_texture(dir_path, "bottom.png");
    if (load_block_side_texture(bt, dir_path) != SUCCESS) {
        if (bt->top)
            sfTexture_destroy(bt->top);
        if (bt->bottom)
            sfTexture_destroy(bt->bottom);
        return ERROR;
    }
    if (!bt->top || !bt->bottom) {
        free_block_texture(bt);
        return ERROR;
    }
    return SUCCESS;
}

static bool file_exists(const char *dir_path, const char *filename)
{
    char path[256];
    struct stat st;

    snprintf(path, sizeof(path), "%s/%s", dir_path, filename);
    return stat(path, &st) == 0;
}

static void item_free(item_t *item)
{
    if (!item)
        return;
    free(item->name);
    free(item);
}

item_t *item_create(const char *dir_path, const char *name)
{
    item_t *item = calloc(1, sizeof(item_t));

    if (!item)
        return NULL;
    item->name = strdup(name);
    if (!item->name) {
        free(item);
        return NULL;
    }
    item->is_block = file_exists(dir_path, ".is_block");
    if (item->is_block) {
        if (load_block_texture(&item->resource.block_texture, dir_path)) {
            item_free(item);
            return NULL;
        }
    } else {
        item->resource.item_texture = load_texture(dir_path, "item.png");
        if (!item->resource.item_texture) {
            item_free(item);
            return NULL;
        }
    }
    return item;
}
