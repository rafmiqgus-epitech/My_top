/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** my_top core program ( no flag )
*/

#include "my.h"

int my_top(void)
{
    initscr();
    cbreak();
    noecho();
    printw("my_top core program\n");
    refresh();
    getch();
    endwin();
    return SUCCESS_CODE;
}
