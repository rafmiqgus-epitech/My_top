/*
** EPITECH PROJECT, 2025
** my_perror.c
** File description:
** error
*/
#include <stdio.h>
#include "../../include/my.h"
#include <unistd.h>

void my_perror(char *message)
{
    write(2, message, my_strlen(message));
}
