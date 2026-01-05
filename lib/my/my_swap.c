/*
** EPITECH PROJECT, 2025
** my_swap.c
** File description:
** task01
*/
void my_swap(int *a, int *b)
{
    int swap = *a;

    *a = *b;
    *b = swap;
}
