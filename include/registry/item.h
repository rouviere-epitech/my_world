/*
** EPITECH PROJECT, 2026
** item.h
** File description:
** Registry's item structure definition
*/
#ifndef ITEM_H
    #define ITEM_H
    #include <SFML/Graphics.h>
    #include <stdbool.h>

typedef struct block_texture_s {
    sfTexture *top;
    sfTexture *bottom;
    sfTexture *front;
    sfTexture *back;
    sfTexture *left;
    sfTexture *right;
} block_texture_t;

typedef union item_resource_u {
    sfTexture *item_texture;
    block_texture_t block_texture;
} item_resource_t;

typedef struct item_s {
    char *name;
    bool is_block;
    item_resource_t resource;
} item_t;

item_t *item_create(const char *dir_path, const char *name);
int item_load_resource(item_t *item, const char *dir_path);
void item_destroy(item_t *item);
void free_block_texture(block_texture_t *bt);

#endif /* ITEM_H */
