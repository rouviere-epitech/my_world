/*
** EPITECH PROJECT, 2026
** block_update.c
** File description:
** Block update functions, including projection and face updates
*/
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/block.h"

static void project_corners(renderer_t *renderer, block_t *block)
{
    sfVector3f pos;
    block_corner_t *corner = NULL;

    for (int i = 0; i < 8; i++) {
        corner = &block->corners[i];
        pos.x = corner->pos.x;
        pos.y = corner->pos.y;
        pos.z = corner->pos.z;
        renderer_project_point(renderer,
            &pos,
            &block->corners[i].projected_pos);
    }
}

static bool all_corners_hidden(renderer_t *renderer, block_t *block)
{
    block_corner_t *corner = NULL;
    sfVector3f pos;
    bool res = true;

    for (int i = 0; i < 8; i++) {
        corner = &block->corners[i];
        pos.x = corner->pos.x;
        pos.y = corner->pos.y;
        pos.z = corner->pos.z;
        corner->visible = renderer_is_point_visible(renderer, &pos);
        if (corner->visible)
            res = false;
    }
    return res;
}

void block_update(game_t *game, block_t *block)
{
    block->has_visible_faces = !all_corners_hidden(&game->renderer, block);
    block->camera_depth = block_calculate_depth(block, game->renderer.camera);
    if (!block->has_visible_faces)
        return;
    project_corners(&game->renderer, block);
    for (int i = 0; i < 6; i++)
        block_face_update(game, block, &block->faces[i]);
}
