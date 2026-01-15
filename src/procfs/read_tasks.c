/*
** EPITECH PROJECT, 2026
** read_tasks.c
** File description:
** task proc
*/

#include "../../include/my_top.h"
#include "../../include/core/snapshot.h"
#include <stdio.h>
#include <dirent.h>

static void count_task_state(char state, info_t *info)
{
    info->total_tasks++;
    if (state == 'R')
        info->running_tasks++;
    if (state == 'S' || state == 'D')
        info->sleeping_tasks++;
    if (state == 'T')
        info->stopped_tasks++;
    if (state == 'Z')
        info->zombie_tasks++;
}

static void process_entry(struct dirent *entry, info_t *info)
{
    char path[256];
    FILE *stat_file;
    char state;

    snprintf(path, sizeof(path), "/proc/%s/stat", entry->d_name);
    stat_file = fopen(path, "r");
    if (stat_file == NULL)
        return;
    fscanf(stat_file, "%*d %*s %c", &state);
    fclose(stat_file);
    count_task_state(state, info);
}

int read_tasks(info_t *info)
{
    DIR *proc_dir = opendir("/proc");
    struct dirent *entry;

    if (proc_dir == NULL)
        return ERROR_CODE;
    info->total_tasks = 0;
    info->running_tasks = 0;
    info->sleeping_tasks = 0;
    info->stopped_tasks = 0;
    info->zombie_tasks = 0;
    entry = readdir(proc_dir);
    while (entry != NULL) {
        if (entry->d_name[0] >= '0' && entry->d_name[0] <= '9')
            process_entry(entry, info);
        entry = readdir(proc_dir);
    }
    closedir(proc_dir);
    return SUCCESS_CODE;
}
