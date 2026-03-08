/*
** EPITECH PROJECT, 2026
** block_render.c
** File description:
** Block rendering functions
*/
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include "game/game.h"
#include "main.h"
#include "world/block.h"
#include "world/contracts.h"

int block_render(game_t *game, block_t *block)
{
    for (int i = 0; i < 6; i++) {
        if (block->faces[i])
            sfRenderWindow_drawVertexArray(game->renderer.window,
                block->faces[i],
                NULL);
    }
    return SUCCESS;
}
