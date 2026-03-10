/*
** EPITECH PROJECT, 2026
** world_init.c
** File description:
** Function to init a world
*/
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "array.h"
#include "game/game.h"
#include "main.h"
#include "world/chunk.h"
#include "world/world.h"

static char *build_map_path(char *map)
{
    char *assets = "assets/maps/";
    char *path = malloc(sizeof(char) * (strlen(assets) + strlen(map) + 1));

    if (!path)
        return NULL;
    for (int i = 0; i < 10; i++)
        path[i] = 0;
    strcat(path, assets);
    strcat(path, map);
    return path;
}

static int mkdir_if_not_exists(const char *path)
{
    struct stat st = {0};

    if (stat(path, &st) == -1) {
        if (mkdir(path, 0755) == -1)
            return ERROR;
    }
    return SUCCESS;
}

int world_init(game_t *game, char *map)
{
    world_t *world = &game->world;

    world->target_block = NULL;
    world->target_face = NULL;
    world->destroying = false;
    world->map_path = build_map_path(map);
    if (!world->map_path || mkdir_if_not_exists(world->map_path) == ERROR)
        return ERROR;
    for (int i = 0; i < 10; i++)
        world->surrounding_chunks[i] = NULL;
    world->chunks = array_create((array_element_destroy_t)chunk_destroy);
    if (!world->chunks) {
        world_clean(world);
        return ERROR;
    }
    world_register_interact_block(game);
    return SUCCESS;
}
