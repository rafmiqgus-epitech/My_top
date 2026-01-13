/*
** EPITECH PROJECT, 2026
** process
** File description:
** my_top
*/

#include "my.h"

int read_process_stat(int pid, process_t *process)
{
    char path[64];
    FILE *file;

    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    file = fopen(path, "r");
    if (!file)
        return ERROR_CODE;
        
    fscanf(file, "%*d %*s %c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %lu %lu %*d %*d %*d %*d %*u %lu %lu %lu",
           &process->state,
           &process->utime,
           &process->stime,
           &process->virtual_mem,
           &process->resident_mem,
           &process->shared_mem);

    fclose(file);
    process->total_time = process->utime + process->stime;

    return SUCCESS_CODE;
}

int read_process_statm(int pid, process_t *process)
{
    char path[64];
    FILE *file;

    snprintf(path, sizeof(path), "/proc/%d/statm", pid);
    file = fopen(path, "r");
    if (!file)
        return ERROR_CODE;
        
    fscanf(file, "%lu %lu %lu",
           &process->virtual_mem,
           &process->resident_mem,
           &process->shared_mem);

    fclose(file);
    return SUCCESS_CODE;
}

int get_username_by_uid(int uid, char *username, size_t size)
{
    FILE *file = fopen("/etc/passwd", "r");
    if (!file)
        return ERROR_CODE;

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char user[32];
        int file_uid;
        sscanf(line, "%31[^:]:x:%d:", user, &file_uid);
        if (file_uid == uid) {
            strncpy(username, user, size);
            fclose(file);
            return SUCCESS_CODE;
        }
    }

    fclose(file);
    return ERROR_CODE;
}

int read_process_info(int pid, process_t *process, unsigned long total_memory)
{
    if (read_process_stat(pid, process) != SUCCESS_CODE)
        return ERROR_CODE;

    // For simplicity, we skip UID retrieval and username mapping in this example
    snprintf(process->user, sizeof(process->user), "unknown");

    process->mem_percent = (float)process->resident_mem / (float)total_memory * 100.0f;

    return SUCCESS_CODE;
}