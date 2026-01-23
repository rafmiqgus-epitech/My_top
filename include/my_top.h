/*
** EPITECH PROJECT, 2026
** my_top.h
** File description:
** main header file
*/

#ifndef MY_TOP_H_
    #define MY_TOP_H_
    #define ERROR_CODE 84
    #define SUCCESS_CODE 0

    #include <time.h>
    #include "cli.h"
    #include "core/system.h"
    #include "core/process.h"

typedef struct loop_ctx_s {
    info_t *info;
    char *uptime_str;
    time_t *now;
    config_t *cfg;
} loop_ctx_t;

int run_my_top(config_t *cfg);

#endif // !MY_TOP_H_
