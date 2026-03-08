/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** world_lower_selected_tiles
*/

#include <SFML/Window/Event.h>
#include "event_handler/event_handler.h"
#include "game/game.h"
#include "main.h"
#include "world/tile.h"
#include <unistd.h>

static int world_lower_selected_tiles(game_t *game, sfEvent *event)
{
    (void)game;
    (void)event;
    for (int i = 0; i < game->world.size_x * game->world.size_y; i++) {
        if (game->world.tiles[i] && game->world.tiles[i]->selected) {
            game->world.tiles[i]->pos.z -= 1;
            write(1, "Tile lowered\n", 13);
        }
    }
    write(1, "Tile selection lowered\n", 24);
    return SUCCESS;
}

void world_register_lower_selected_tiles(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyE;
    handler->handle_general = world_lower_selected_tiles;
    game_add_event_handler(game, handler);
}
