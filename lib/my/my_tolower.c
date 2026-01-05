/*
** EPITECH PROJECT, 2025
** my_tolower.c
** File description:
** Convert a single character to lowercase
*/

char my_tolower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + 32;
    return c;
}
