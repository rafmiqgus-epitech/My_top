/*
** EPITECH PROJECT, 2025
** my_strdup.c
** File description:
** Duplicate a string
*/

#include <stdlib.h>
#include "../../include/my.h"

char *my_strdup(char const *src)
{
    char *new;
    int i = 0;

    if (src == NULL)
        return NULL;
    new = malloc(sizeof(char) * (my_strlen(src) + 1));
    if (new == NULL)
        return NULL;
    while (src[i] != '\0') {
        new[i] = src[i];
        i++;
    }
    new[i] = '\0';
    return new;
}
