/*
** EPITECH PROJECT, 2026
** block_create.c
** File description:
** Block creation and initialization functions
*/
#include <SFML/Graphics.h>
#include <SFML/Graphics/BlendMode.h>
#include <SFML/Graphics/Transform.h>
#include <stdlib.h>
#include "main.h"
#include "registry/item.h"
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

static void init_face_states(block_face_t *face, sfTexture *texture)
{
    face->states.texture = texture;
    face->states.blendMode = sfBlendAlpha;
    face->states.transform = sfTransform_Identity;
    face->states.shader = NULL;
}

static void append_face_vertices(block_face_t *face,
    const sfVector2u *texture_size)
{
    sfVertex vertex;

    vertex.position.x = 0;
    vertex.position.y = 0;
    vertex.color = sfWhite;
    sfVertexArray_setPrimitiveType(face->vertices, sfQuads);
    for (int i = 0; i < 4; i++) {
        vertex.texCoords.x = (i == 1 || i == 2) ? 0 : texture_size->x;
        vertex.texCoords.y = (i == 2 || i == 3) ? 0 : texture_size->y;
        sfVertexArray_append(face->vertices, vertex);
    }
}

static int create_face_vertices(block_t *block, face_type_t face_type)
{
    block_face_t *face = &block->faces[face_type];
    sfTexture *texture = item_get_face_texture(block->item, face_type);
    sfVector2u texture_size = sfTexture_getSize(texture);

    init_face_states(face, texture);
    face->vertices = sfVertexArray_create();
    if (!face->vertices)
        return ERROR;
    append_face_vertices(face, &texture_size);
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
        if (create_face_vertices(block, i) == ERROR)
            return ERROR;
        if (!block->item->is_transparent)
            update_face_occlusion(block, i);
    }
    return SUCCESS;
}

block_t *block_create(world_t *world, vector3i_t *pos, item_t *item)
{
    block_t *block = malloc(sizeof(block_t));

    if (!block)
        return NULL;
    block->pos = *pos;
    block->camera_depth = 0;
    block->has_visible_faces = false;
    block->world = world;
    block->item = item;
    for (int i = 0; i < 6; i++)
        block->faces[i].vertices = NULL;
    create_corners(block);
    if (create_faces(block) == ERROR) {
        block_destroy(block);
        return NULL;
    }
    return block;
}
