/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** game_add_general_event_handler
*/

#include "event_handler/event_handler.h"
#include "main.h"

int game_add_general_event_handler(void)
{
    if (event_handler_create_general() == ERROR)
        return ERROR;
    return SUCCESS;
}
