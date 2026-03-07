/*
** EPITECH PROJECT, 2026
** event_handler_.h
** File description:
** Event handler structure and related function declarations
*/
#ifndef EVENT_HANDLER_H
    #define EVENT_HANDLER_H
    #include <SFML/Graphics.h>
    #include <SFML/Window/Event.h>
    #include "game/game.h"

typedef enum event_handler_type_e {
    EVENT_HANDLER_TYPE_GENERAL,
    EVENT_HANDLER_TYPE_SPRITE
} event_handler_type_t;

typedef struct event_handler_s {
    event_handler_type_t type;
    sfEventType event_type;

    int (*handle_general)(game_t *game, sfEvent *event);

    sfSprite *sprite;
    int (*handle_sprite)(game_t *game, sfEvent *event, sfSprite *sprite);
} event_handler_t;

void handle_event(sfRenderWindow *window, sfEvent event);

#endif /* EVENT_HANDLER_H */
