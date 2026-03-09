/*
** EPITECH PROJECT, 2026
** block_render.c
** File description:
** Block rendering functions
*/
#include <SFML/Graphics.h>
#include <SFML/System/Vector2.h>
#include "game/game.h"
#include "main.h"
#include "world/block.h"
#include "world/contracts.h"

int block_render(game_t *game, block_t *block)
{
    block_face_t *face = NULL;
    sfRenderWindow *window = game->renderer.window;
    bool is_target = game->world.target_block == block;

    if (!block->has_visible_faces)
        return SUCCESS;
    for (int i = 0; i < 6; i++) {
        face = &block->faces[i];
        if (!face->vertices || face->occluded || !face->visible ||
            !face->front_facing)
            continue;
        sfRenderWindow_drawVertexArray(window, face->vertices, &face->states);
        block_face_render_border(game, &block->faces[i], is_target);
    }
    return SUCCESS;
}
