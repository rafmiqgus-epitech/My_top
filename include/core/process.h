/*
** EPITECH PROJECT, 2026
** process.h
** File description:
** process handling
*/

#ifndef PROCESS_H_
    #define PROCESS_H_

typedef struct process_s {
    int pid;
    char user[32];
    int priority;
    int nice;
    unsigned long virtual_mem;
    unsigned long resident_mem;
    unsigned long shared_mem;
    char state;
    float cpu_percent;
    float mem_percent;
    unsigned long total_time;
    unsigned long stime;
    unsigned long utime;
    char command[256];
} process_t;

#endif // !PROCESS_H_

