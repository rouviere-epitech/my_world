/*
** EPITECH PROJECT, 2026
** block_destroy.c
** File description:
** Block destruction functions
*/
#include <stdlib.h>
#include "world/block.h"
#include "world/contracts.h"
#include "world/world.h"

static void update_neighbor_occlusion(block_t *block)
{
    block_face_t *face = NULL;
    block_t *neighbor = NULL;

    for (int i = 0; i < 6; i++) {
        face = &block->faces[i];
        if (!face->occluded)
            continue;
        neighbor = block_get_neighbor(block, face->type);
        if (!neighbor)
            continue;
        neighbor->faces[block_face_get_opposite(face->type)].occluded = false;
    }
}

void block_destroy(block_t *block)
{
    if (!block)
        return;
    if (!block->item->is_transparent && !block->world->destroying)
        update_neighbor_occlusion(block);
    for (int i = 0; i < 6; i++) {
        if (block->faces[i].vertices)
            sfVertexArray_destroy(block->faces[i].vertices);
    }
    free(block);
}
