/*
** EPITECH PROJECT, 2026
** chunk_init.c
** File description:
** Init chunk by loading or generating it
*/
#include <unistd.h>
#include "game/game.h"
#include "main.h"
#include "world/chunk.h"

static int file_exists(const char *path)
{
    if (access(path, F_OK) == 0)
        return 1;
    return 0;
}

int chunk_init(game_t *game, chunk_t *chunk)
{
    if (file_exists(chunk->path)) {
        if (chunk_load(game, chunk) == ERROR)
            return ERROR;
    } else {
        if (chunk_generate(game, chunk) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}
