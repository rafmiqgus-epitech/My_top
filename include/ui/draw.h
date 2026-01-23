/*
** EPITECH PROJECT, 2026
** draw.h
** File description:
** render header
*/

#ifndef DRAW_H_
    #define DRAW_H_

    #include "../core/process.h"

struct tm;

int display_info(info_t *info, struct tm *timeinfo, const char *uptime_str,
    const char *username);
void display_processes(process_list_t *list, const char *username);

#endif // !DRAW_H_
