/*
** EPITECH PROJECT, 2026
** read_process_status.c
** File description:
** read process status
*/

#include <stdbool.h>
#include <stdio.h>
#include <pwd.h>
#include <string.h>
#include "../../include/core/process.h"

static bool process_status_file(process_t *process, FILE *file)
{
    char buff[2046];
    unsigned int uid;
    struct passwd *pw;
    int n;

    while (fgets(buff, sizeof(buff), file)) {
        if (strncmp(buff, "Uid:", 4) != 0)
            continue;
        n = sscanf(buff, "Uid:%u", &uid);
        if (n != STATUS_FIELDS)
            return false;
        pw = getpwuid((uid_t)uid);
        if (!pw || !pw->pw_name)
            snprintf(process->user, sizeof(process->user), "%s", "Unknown");
        else
            snprintf(process->user, sizeof(process->user), "%s", pw->pw_name);
        return true;
    }
    return false;
}

bool read_process_status(int pid, process_t *process)
{
    char path[256];
    FILE *status_file;

    snprintf(path, sizeof(path), "/proc/%d/status", pid);
    status_file = fopen(path, "r");
    if (status_file == NULL)
        return false;
    if (!process_status_file(process, status_file)) {
        fclose(status_file);
        return false;
    }
    fclose(status_file);
    return true;
}
