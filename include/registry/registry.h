/*
** EPITECH PROJECT, 2026
** registry.h
** File description:
** Registry header file: item manager
*/
#ifndef REGISTRY_H
    #define REGISTRY_H
    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #include "array.h"
    #include "registry/item.h"
typedef struct registry_s {
    array_t *items;
} registry_t;

registry_t *registry_create(void);
int registry_register_all(registry_t *registry);
void registry_destroy(registry_t *registry);
item_t *registry_get_item(registry_t *registry, const char *name);

#endif /* REGISTRY_H */
