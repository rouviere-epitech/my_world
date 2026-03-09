/*
** EPITECH PROJECT, 2026
** block_face_init.c
** File description:
** Functions to initialize block faces
*/
#include <SFML/Graphics.h>
#include "main.h"
#include "world/block.h"

static void init_face_states(block_face_t *face, sfTexture *texture)
{
    face->states.texture = texture;
    face->states.blendMode = sfBlendAlpha;
    face->states.transform = sfTransform_Identity;
    face->states.shader = NULL;
}

static void append_quad_vertices(sfVertexArray *vertices,
    const sfVector2u *texture_size,
    sfVector2u *pos,
    float step)
{
    float u0 = pos->y * step;
    float u1 = (pos->y + 1) * step;
    float v0 = (SUBDIVISIONS - pos->x - 1) * step;
    float v1 = (SUBDIVISIONS - pos->x) * step;
    float u = 0.0f;
    float v = 0.0f;
    sfVertex vertex;

    vertex.color = sfWhite;
    vertex.position.x = 0;
    vertex.position.y = 0;
    for (int i = 0; i < 4; i++) {
        u = (i == 0 || i == 3) ? u0 : u1;
        v = (i == 0 || i == 1) ? v1 : v0;
        vertex.texCoords.x = u * texture_size->x;
        vertex.texCoords.y = v * texture_size->y;
        sfVertexArray_append(vertices, vertex);
    }
}

static void append_face_vertices(block_face_t *face,
    const sfVector2u *texture_size)
{
    float step = 1.0f / SUBDIVISIONS;
    sfVector2u pos = {0, 0};

    sfVertexArray_setPrimitiveType(face->vertices, sfQuads);
    for (pos.x = 0; pos.x < SUBDIVISIONS; pos.x++) {
        for (pos.y = 0; pos.y < SUBDIVISIONS; pos.y++) {
            append_quad_vertices(face->vertices, texture_size, &pos, step);
        }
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

int block_face_init(block_t *block, int i)
{
    block_face_t *face = &block->faces[i];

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
    return SUCCESS;
}
