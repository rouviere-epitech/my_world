/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** main
*/

#include "game/game.h"
#include "main.h"
#include "utils.h"

static int display_usage(void)
{
    if (my_putstr("World simulation\n"))
        return ERROR;
    if (my_putstr("USAGE\n"))
        return ERROR;
    if (my_putstr("     ./world (no options)\n"))
        return ERROR;
    return SUCCESS;
}

static int display_error(void)
{
    if (my_putstr("./my_world: no arguments are required\n"))
        return ERROR;
    if (my_putstr("retry with -h\n"))
        return ERROR;
    return ERROR;
}

int main(int argc, char *argv[])
{
    if (argc == 2 && my_strcmp(argv[1], "-h") == 0)
        return display_usage();
    if (argc != 1) {
        return display_error();
    }
    return game_screen();
}
