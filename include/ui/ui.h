/*
** EPITECH PROJECT, 2026
** ui.h
** File description:
** ui handling
*/

#ifndef UI_H_
    #define UI_H_

    #include "../my_top.h"

struct tm;

void init_ncurses(float delay);
int ui_render_frame(info_t *info, struct tm *timeinfo, const char *uptime_str,
    const char *username);

#endif // !UI_H_
