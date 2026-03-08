/*
** EPITECH PROJECT, 2026
** block_create.c
** File description:
** Block creation and initialization functions
*/
#include <SFML/Graphics/Color.h>
#include <stdlib.h>
#include "main.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/contracts.h"

static void create_corners(block_t *block)
{
    for (int i = 0; i < 8; i++) {
        block->corners[i].pos.x = block->pos.x + CORNERS[i].x;
        block->corners[i].pos.y = block->pos.y + CORNERS[i].y;
        block->corners[i].pos.z = block->pos.z + CORNERS[i].z;
    }
}

static int create_face_vertices(block_face_t *face)
{
    sfVertex vertex;
    const sfColor FACE_COLORS[6] =
        {sfRed, sfGreen, sfBlue, sfYellow, sfCyan, sfMagenta};

    vertex.position.x = 0;
    vertex.position.y = 0;
    vertex.color = FACE_COLORS[face->type];
    face->vertices = sfVertexArray_create();
    if (!face->vertices)
        return ERROR;
    sfVertexArray_setPrimitiveType(face->vertices, sfQuads);
    for (int j = 0; j < 4; j++)
        sfVertexArray_append(face->vertices, vertex);
    return SUCCESS;
}

static void set_face_corners(block_t *block, int face_index)
{
    for (int i = 0; i < 4; i++) {
        block->faces[face_index].corners[i] =
            &block->corners[FACE_CORNER_INDICES[face_index][i]];
    }
}

static void update_face_occlusion(block_t *block, int face_index)
{
    block_t *neighbor = block_get_neighbor(block, face_index);

    if (!neighbor) {
        block->faces[face_index].occluded = false;
        return;
    }
    block->faces[face_index].occluded = true;
    neighbor->faces[block_face_get_opposite(face_index)].occluded = true;
}

static int create_faces(block_t *block)
{
    block_face_t *face = NULL;

    for (int i = 0; i < 6; i++) {
        face = &block->faces[i];
        face->front_facing = false;
        face->type = i;
        block->has_visible_faces = true;
        block->camera_depth = 0;
        face->occluded = false;
        face->visible = false;
        set_face_corners(block, i);
        if (create_face_vertices(&block->faces[i]) == ERROR)
            return ERROR;
        update_face_occlusion(block, i);
    }
    return SUCCESS;
}

block_t *block_create(world_t *world, vector3i_t *pos)
{
    block_t *block = malloc(sizeof(block_t));

    if (!block)
        return NULL;
    block->pos = *pos;
    block->camera_depth = 0;
    block->has_visible_faces = false;
    block->world = world;
    for (int i = 0; i < 6; i++)
        block->faces[i].vertices = NULL;
    create_corners(block);
    if (create_faces(block) == ERROR) {
        block_destroy(block);
        return NULL;
    }
    return block;
}
