/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** item_load_resource
*/
#include <stdbool.h>
#include <stdio.h>
#include <sys/stat.h>
#include "main.h"
#include "registry/item.h"

static bool file_exists(const char *dir_path, const char *filename)
{
    char path[256];
    struct stat st;

    snprintf(path, sizeof(path), "%s/%s", dir_path, filename);
    return stat(path, &st) == 0;
}

static sfTexture *
try_load(const char *dir_path, const char *base, const char *ext)
{
    char path[256];
    struct stat st;

    snprintf(path, sizeof(path), "%s/%s.%s", dir_path, base, ext);
    if (stat(path, &st) != 0)
        return NULL;
    return sfTexture_createFromFile(path, NULL);
}

static sfTexture *load_texture(const char *dir_path, const char *basename)
{
    sfTexture *tex = try_load(dir_path, basename, "jpg");

    if (tex)
        return tex;
    return try_load(dir_path, basename, "png");
}

static void destroy_side_textures(block_texture_t *bt)
{
    if (bt->front)
        sfTexture_destroy(bt->front);
    if (bt->back)
        sfTexture_destroy(bt->back);
    if (bt->left)
        sfTexture_destroy(bt->left);
    if (bt->right)
        sfTexture_destroy(bt->right);
}

static int load_separate_side_textures(block_texture_t *bt,
    const char *dir_path)
{
    bt->front = load_texture(dir_path, "front");
    bt->back = load_texture(dir_path, "back");
    bt->left = load_texture(dir_path, "left");
    bt->right = load_texture(dir_path, "right");
    if (!bt->front || !bt->back || !bt->left || !bt->right) {
        destroy_side_textures(bt);
        return ERROR;
    }
    return SUCCESS;
}

static int load_block_side_texture(block_texture_t *bt, const char *dir_path)
{
    sfTexture *texture = load_texture(dir_path, "side");

    if (texture) {
        bt->front = texture;
        bt->back = texture;
        bt->left = texture;
        bt->right = texture;
        return SUCCESS;
    }
    return load_separate_side_textures(bt, dir_path);
}

static void set_all_block_faces(block_texture_t *bt, sfTexture *texture)
{
    bt->top = texture;
    bt->bottom = texture;
    bt->front = texture;
    bt->back = texture;
    bt->left = texture;
    bt->right = texture;
}

static void destroy_top_bottom(block_texture_t *bt)
{
    if (bt->top)
        sfTexture_destroy(bt->top);
    if (bt->bottom)
        sfTexture_destroy(bt->bottom);
}

static int load_block_texture(block_texture_t *bt, const char *dir_path)
{
    sfTexture *texture = load_texture(dir_path, "face");

    if (texture) {
        set_all_block_faces(bt, texture);
        return SUCCESS;
    }
    bt->top = load_texture(dir_path, "top");
    bt->bottom = load_texture(dir_path, "bottom");
    if (load_block_side_texture(bt, dir_path) != SUCCESS) {
        destroy_top_bottom(bt);
        return ERROR;
    }
    if (!bt->top || !bt->bottom) {
        free_block_texture(bt);
        return ERROR;
    }
    return SUCCESS;
}

int item_load_resource(item_t *item, const char *dir_path)
{
    item->is_block = file_exists(dir_path, ".is_block");
    item->is_transparent = file_exists(dir_path, ".is_transparent");
    if (item->is_block) {
        if (load_block_texture(&item->resource.block_texture, dir_path))
            return ERROR;
        return SUCCESS;
    }
    item->resource.item_texture = load_texture(dir_path, "item");
    if (!item->resource.item_texture)
        return ERROR;
    return SUCCESS;
}
