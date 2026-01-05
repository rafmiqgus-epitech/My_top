/*
** EPITECH PROJECT, 2025
** my_strcmp.c
** File description:
** Compare two strings
*/

int my_strcmp(char const *s1, char const *s2)
{
    while (*s1 && *s2) {
        if (*s1 != *s2)
            return *s1 - *s2;
        s1++;
        s2++;
    }
    return *s1 - *s2;
}
