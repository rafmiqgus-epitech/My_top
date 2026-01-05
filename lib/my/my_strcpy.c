/*
** EPITECH PROJECT, 2025
** my_strcpy.c
** File description:
** Task01 Day 05
*/
#include <unistd.h>
#include <stdio.h>
#include "../../include/my.h"

char *my_strcpy(char *dest, char const *src)
{
    char *dest_tempo = dest;

    while (*src != '\0') {
        *dest = *src;
        src++;
        dest++;
    }
    *dest = '\0';
    return dest_tempo;
}
