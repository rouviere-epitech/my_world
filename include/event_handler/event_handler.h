/*
** EPITECH PROJECT, 2026
** event_handler_.h
** File description:
** Event handler structure and related function declarations
*/
#ifndef EVENT_HANDLER_H
#define EVENT_HANDLER_H
#include <SFML/Graphics.h>
#include <SFML/Graphics/Types.h>
#include <SFML/Window/Event.h>
#include "game/contracts.h"

typedef enum event_handler_type_e {
    EVENT_HANDLER_TYPE_GENERAL,
    EVENT_HANDLER_TYPE_ELEMENT
} event_handler_type_t;

typedef int (*handle_general_t)(game_t *game, sfEvent *event);
typedef int (*handle_element_t)(game_t *game, sfEvent *event, void *element);

typedef struct event_handler_s {
    event_handler_type_t type;
    sfEventType event_type;

    handle_general_t handle_general;

    void *element;
    sfVertexArray *skeleton;
    handle_element_t handle_element;
} event_handler_t;

void handle_event(sfRenderWindow *window, sfEvent event);

event_handler_t *event_handler_create_general(sfEventType event_type,
    handle_general_t handle_general);
event_handler_t *event_handler_create_element(sfEventType event_type,
    handle_element_t handle_element,
    void *element,
    sfVertexArray *skeleton);

int event_handler_on_event(game_t *game,
    event_handler_t *handler,
    sfEvent event);
void event_handler_destroy(event_handler_t *event_handler);

#endif /* EVENT_HANDLER_H */
