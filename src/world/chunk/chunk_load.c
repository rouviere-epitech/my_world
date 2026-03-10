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
    char *x = strtok(line, ",");
    char *y = strtok(NULL, ",");
    char *z = strtok(NULL, ",");
    char *item_name = strtok(NULL, ",\n");
    size_t len = item_name ? strlen(item_name) : 0;
    item_t *item = NULL;

    if (!x || !y || !z || !item_name)
        return ERROR;
    pos.x = atoi(x);
    pos.y = atoi(y);
    pos.z = atoi(z);
    if (len > 0 && item_name[len - 1] == '\n')
        item_name[len - 1] = '\0';
    item = registry_get_item(game->registry, item_name);
    return item ? create_block_at(&game->world, chunk, item, &pos) : ERROR;
}

int chunk_load(game_t *game, chunk_t *chunk)
{
    FILE *file = fopen(chunk->path, "r");
    char line[256];

    if (!file)
        return ERROR;
    setvbuf(file, NULL, _IOFBF, BUFFER_LEN);
    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) <= 1)
            continue;
        if (handle_line(game, chunk, line) == ERROR) {
            fclose(file);
            return ERROR;
        }
    }
    fclose(file);
    return SUCCESS;
}
