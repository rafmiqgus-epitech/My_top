/*
** EPITECH PROJECT, 2026
** read_process_statm.c
** File description:
** read process statm
*/

#include <stdbool.h>
#include <stdio.h>
#include "../../include/core/process.h"

static bool process_statm_file(process_t *process, FILE *file)
{
    char buff[2046];
    const char *fmt = "%*lu %lu %lu %*lu %*lu %*lu %*lu";
    int n;

    if (!fgets(buff, sizeof(buff), file))
        return false;
    n = sscanf(buff, fmt, &process->resident_mem, &process->shared_mem);
    if (n != STATM_FIELDS)
        return false;
    return true;
}

bool read_process_statm(int pid, process_t *process)
{
    char path[256];
    FILE *statm_file;

    snprintf(path, sizeof(path), "/proc/%d/statm", pid);
    statm_file = fopen(path, "r");
    if (statm_file == NULL)
        return false;
    if (!process_statm_file(process, statm_file)) {
        fclose(statm_file);
        return false;
    }
    fclose(statm_file);
    return true;
}
