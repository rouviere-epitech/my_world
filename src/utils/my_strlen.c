/*
** EPITECH PROJECT, 2026
** my_strlen.c
** File description:
** Get the length of a string
*/
#include <unistd.h>
#include "utils.h"

int my_strlen(char const *str)
{
    int len = 0;

    while (str[len])
        len++;
    return len;
}
