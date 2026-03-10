/*
** EPITECH PROJECT, 2026
** chunk_load.c
** File description:
** Function to load a chunk
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game/game.h"
#include "main.h"
#include "registry/registry.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/chunk.h"

static int
create_block_at(world_t *world, chunk_t *chunk, item_t *item, vector3i_t *pos)
{
    block_t *block = NULL;

    block = block_create(world, pos, item);
    if (!block)
        return ERROR;
    return array_push(chunk->blocks, block);
}

static int handle_line(game_t *game, chunk_t *chunk, char *line)
{
    vector3i_t pos = {0, 0, 0};
    item_t *item = NULL;
    char *item_name = NULL;

    pos.x = atoi(strtok(line, ","));
    pos.y = atoi(strtok(NULL, ","));
    pos.z = atoi(strtok(NULL, ","));
    item_name = strtok(NULL, ",\n");
    if (!item_name)
        return ERROR;
    item = registry_get_item(game->registry, item_name);
    if (!item)
        return ERROR;
    return create_block_at(&game->world, chunk, item, &pos);
}

int chunk_load(game_t *game, chunk_t *chunk)
{
    FILE *file = fopen(chunk->path, "r");
    char line[256];
    char *res = NULL;

    if (!file)
        return ERROR;
    res = fgets(line, sizeof(line), file);
    while (res && strlen(line) > 0) {
        if (handle_line(game, chunk, line) == ERROR) {
            fclose(file);
            return ERROR;
        }
        res = fgets(line, sizeof(line), file);
    }
    fclose(file);
    return SUCCESS;
}
