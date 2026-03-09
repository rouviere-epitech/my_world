/*
** EPITECH PROJECT, 2026
** block_create.c
** File description:
** Block creation and initialization functions
*/
#include <SFML/Graphics.h>
#include <SFML/Graphics/BlendMode.h>
#include <SFML/Graphics/Transform.h>
#include <SFML/System/Vector2.h>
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

static int create_faces(block_t *block)
{
    for (int i = 0; i < 6; i++) {
        if (block_face_init(block, i) == ERROR)
            return ERROR;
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
