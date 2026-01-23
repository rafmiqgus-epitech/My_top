/*
** EPITECH PROJECT, 2026
** read_process_stat.c
** File description:
** read process stat
*/

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "../../include/core/process.h"

static char *clean_stat_buffer(char *buff)
{
    char *clean_buff;

    clean_buff = strrchr(buff, ')');
    if (!clean_buff)
        return NULL;
    clean_buff++;
    while (*clean_buff == ' ')
        clean_buff++;
    return clean_buff;
}

static void apply_stat_values(process_t *process, long priority, long nice)
{
    process->nice = (int)nice;
    process->priority = (int)priority;
    process->total_time = process->utime + process->stime;
    process->cpu_percent = 0.0;
}

static bool process_stat_file(process_t *process, FILE *file)
{
    char buff[2046];
    char *clean_buff;
    const char *fmt = " %c %*ld %*ld %*ld %*ld %*ld %*lu %*lu "
        "%*lu %*lu %*lu %lu %lu %*ld %*ld %ld %ld %*ld %*ld %llu %lu %*ld";
    int n;
    long priority;
    long nice;

    if (!fgets(buff, sizeof(buff), file))
        return false;
    clean_buff = clean_stat_buffer(buff);
    if (!clean_buff)
        return false;
    n = sscanf(clean_buff, fmt, &process->state, &process->utime,
        &process->stime, &priority, &nice, &process->starttime,
        &process->virtual_mem);
    if (n != 7)
        return false;
    apply_stat_values(process, priority, nice);
    return true;
}

bool read_process_stat(int pid, process_t *process)
{
    char path[256];
    FILE *stat_file;

    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    stat_file = fopen(path, "r");
    if (stat_file == NULL)
        return false;
    if (!process_stat_file(process, stat_file)) {
        fclose(stat_file);
        return false;
    }
    fclose(stat_file);
    return true;
}
