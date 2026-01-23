/*
** EPITECH PROJECT, 2026
** read_process_cmdline.c
** File description:
** read process cmdline
*/

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "../../include/core/process.h"

static bool read_comm_fallback(int pid, process_t *process)
{
    char path[256];
    FILE *comm_file;
    char buff[256];
    size_t len;

    snprintf(path, sizeof(path), "/proc/%d/comm", pid);
    comm_file = fopen(path, "r");
    if (!comm_file)
        return false;
    if (fgets(buff, sizeof(buff), comm_file)) {
        len = strlen(buff);
        if (len > 0 && buff[len - 1] == '\n')
            buff[len - 1] = '\0';
        snprintf(process->command, sizeof(process->command), "[%s]", buff);
    }
    fclose(comm_file);
    return true;
}

static bool process_cmdline_file(process_t *process, FILE *file, int pid)
{
    char buff[8192];
    size_t rbytes;

    rbytes = fread(buff, 1, sizeof(buff) - 1, file);
    if (rbytes == 0)
        return read_comm_fallback(pid, process);
    for (size_t i = 0; i < rbytes; ++i) {
        if (buff[i] == '\0')
            buff[i] = ' ';
    }
    buff[rbytes] = '\0';
    snprintf(process->command, sizeof(process->command), "%s", buff);
    return true;
}

bool read_process_cmdline(int pid, process_t *process)
{
    char path[256];
    FILE *cmdline_file;

    snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);
    cmdline_file = fopen(path, "r");
    if (cmdline_file == NULL)
        return false;
    if (!process_cmdline_file(process, cmdline_file, pid)) {
        fclose(cmdline_file);
        return false;
    }
    fclose(cmdline_file);
    return true;
}
