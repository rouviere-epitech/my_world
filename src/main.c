/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** main
*/
#include "main.h"
#include <stdio.h>
#include <string.h>
#include "game/game.h"

static int display_usage(void)
{
    if (puts("World simulation"))
        return ERROR;
    if (puts("USAGE"))
        return ERROR;
    if (puts("     ./world (no options)"))
        return ERROR;
    return SUCCESS;
}

static int display_error(void)
{
    if (puts(
            "./my_world [map_name(optional)]: default map_name is \"default\""))
        return ERROR;
    if (puts("retry with -h"))
        return ERROR;
    return ERROR;
}

int main(int argc, char *argv[])
{
    if (argc == 2 && strcmp(argv[1], "-h") == 0)
        return display_usage();
    if (argc > 2) {
        return display_error();
    }
    return game_start(argv[1]);
}
