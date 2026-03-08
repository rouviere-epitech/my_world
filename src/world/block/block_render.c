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

static void block_render_border(game_t *game, block_t *block)
{
    sfVertex vertex;
    sfVertexArray *border = sfVertexArray_create();

    if (!border)
        return;
    vertex.position.x = 0;
    vertex.position.y = 0;
    vertex.color = sfWhite;
    sfVertexArray_setPrimitiveType(border, sfLines);
    for (int i = 0; i < 6; i++) {
        if (block->faces[i]) {
            for (int j = 0; j < 4; j++) {
                vertex.position =
                    ((sfVertex *)sfVertexArray_getVertex(block->faces[i], j))
                        ->position;
                sfVertexArray_append(border, vertex);
            }
        }
    }
    sfRenderWindow_drawVertexArray(game->renderer.window, border, NULL);
    sfVertexArray_destroy(border);
}

int block_render(game_t *game, block_t *block)
{
    for (int i = 0; i < 6; i++) {
        if (block->faces[i])
            sfRenderWindow_drawVertexArray(game->renderer.window,
                block->faces[i],
                NULL);
    }
    block_render_border(game, block);
    return SUCCESS;
}
