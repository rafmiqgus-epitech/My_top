/*
** EPITECH PROJECT, 2026
** read_system.h
** File description:
** system header
*/

#ifndef READ_SYSTEM_H_
    #define READ_SYSTEM_H_

    #include "../core/system.h"
    #include "../core/snapshot.h"

int read_uptime(unsigned long *uptime);
int read_loadavg(double loadavg[3]);
int read_cpu_stat(cpu_info_t *stats);
int read_meminfo(info_t *info);

#endif // ! READ_SYSTEM_H_
