/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** registry_destroy
*/

#include "registry/registry.h"
#include <stdlib.h>

void registry_destroy(registry_t *registry)
{
    if (registry == NULL)
        return;
    array_destroy(registry->items, 1);
    free(registry);
}
