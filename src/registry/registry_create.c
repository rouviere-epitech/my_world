/*
** EPITECH PROJECT, 2026
** registry_create.c
** File description:
** Function to create a registry
*/
#include <stdlib.h>
#include "main.h"
#include "registry/item.h"
#include "registry/registry.h"

registry_t *registry_create(void)
{
    registry_t *registry = malloc(sizeof(registry_t));

    if (!registry)
        return NULL;
    registry->items = array_create((array_element_destroy_t)item_destroy);
    if (!registry->items) {
        free(registry);
        return NULL;
    }
    if (registry_register_all(registry) != SUCCESS) {
        registry_destroy(registry);
        return NULL;
    }
    return registry;
}
