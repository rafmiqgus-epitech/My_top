/*
** EPITECH PROJECT, 2026
** draw.h
** File description:
** render header
*/

#ifndef DRAW_H_
    #define DRAW_H_

struct tm;

int display_info(info_t *info, struct tm *timeinfo, const char *uptime_str);

#endif // !DRAW_H_
