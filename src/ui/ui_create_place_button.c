/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_create_raise_button
*/

#include "ui/ui.h"
#include "utils.h"
#include "world/block.h"
#include "camera/camera.h"
#include <SFML/System/Vector3.h>
#include "game/game.h"
#include "world/world.h"
#include "vector3i.h"
#include <stdlib.h>

static int world_add_block(world_t *world, block_t *block)
{
    if (!world || !block)
        return -1;
    array_push(world->chunks, block);
    return 0;
}

static void on_place_block_click(void *data)
{
    block_t *block = (block_t *)data;
    block_t *neighbor = block_get_neighbor(block, FACE_TOP);
    vector3i_t new_pos = block->pos;
    block_t *new_block = NULL;

    if (neighbor)
        return;
    new_pos = block->pos;
    new_pos.z += 1;
    new_block = block_create(block->world, &new_pos);
    if (new_block) {
        world_add_block(block->world, new_block);
    }
}

ui_element_t *ui_create_place_button(void)
{
    ui_element_t *button = malloc(sizeof(ui_element_t));

    if (!button)
        return NULL;
    button->pos = (sfVector2f){100, 100};
    button->size = (sfVector2f){200, 50};
    button->text = "Place Block";
    button->on_click = on_place_block_click;
    return button;
}
