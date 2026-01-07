/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** Memory information functions
*/

#include "my.h"

static void parse_mem_field(char *label, unsigned long value,
    info_t *info, int *found)
{
    if (strcmp(label, "MemTotal:") == 0) {
        info->mem_info.mem_total = value;
        (*found)++;
    }
    if (strcmp(label, "MemFree:") == 0) {
        info->mem_info.mem_free = value;
        (*found)++;
    }
    if (strcmp(label, "Buffers:") == 0) {
        info->mem_info.buffers = value;
        (*found)++;
    }
    if (strcmp(label, "Cached:") == 0) {
        info->mem_info.cached = value;
        (*found)++;
    }
}

static int mem_error(char *msg)
{
    my_perror(msg);
    return ERROR_CODE;
}

int read_meminfo(info_t *info)
{
    FILE *file = fopen("/proc/meminfo", "r");
    char label[32];
    unsigned long value;
    char unit[8];
    int found = 0;

    if (file == NULL)
        return mem_error("Error opening /proc/meminfo");
    while (fscanf(file, "%31s %lu %7s", label, &value, unit) == 3) {
        parse_mem_field(label, value, info, &found);
        if (found == 4)
            break;
    }
    fclose(file);
    if (found < 4)
        return mem_error("Error reading memory info");
    return SUCCESS_CODE;
}
