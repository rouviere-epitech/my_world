/*
** EPITECH PROJECT, 2026
** my_putstr.c
** File description:
** Print a string to the standard output
*/
#include <unistd.h>
#include "main.h"
#include "utils.h"

int my_putstr(char const *str)
{
    if (!str)
        return ERROR;
    if (write(STDOUT, str, my_strlen(str)) < 0)
        return ERROR;
    return SUCCESS;
}
