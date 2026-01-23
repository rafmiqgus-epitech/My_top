/*
** EPITECH PROJECT, 2026
** ui.c
** File description:
** init/teardown ncurse, ui loop
*/

#include <ncurses.h>
#include "../../include/my_top.h"
#include "../../include/ui/draw.h"

void init_ncurses(float delay)
{
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    mousemask(0, NULL);
    timeout((int)(delay * 1000));
}

int ui_render_frame(info_t *info, struct tm *timeinfo, const char *uptime_str,
    const char *username)
{
    erase();
    if (display_info(info, timeinfo, uptime_str, username) == ERROR_CODE) {
        endwin();
        return ERROR_CODE;
    }
    refresh();
    return SUCCESS_CODE;
}
