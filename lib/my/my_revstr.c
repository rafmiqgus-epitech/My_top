/*
** EPITECH PROJECT, 2025
** my_evil_str.c
** File description:
** task04
*/
#include <stdio.h>

char *my_revstr(char *str)
{
    char *start = str;
    char *end = str;
    char temp;

    while (*end != '\0') {
        end++;
    }
    end--;
    while (start < end) {
        temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
    return str;
}
