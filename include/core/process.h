/*
** EPITECH PROJECT, 2026
** process.h
** File description:
** process handling
*/

#ifndef PROCESS_H_
    #define PROCESS_H_
    #define STAT_FIELDS 6
    #define STATM_FIELDS 2
    #define STATUS_FIELDS 1

    #include <stddef.h>
    #include <stdbool.h>
    #include <stdio.h>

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
    unsigned long long starttime;
    char command[8192];
} process_t;

typedef struct process_node_s {
    process_t proc;
    struct process_node_s *next;
} process_node_t;

typedef struct process_list_s {
    process_node_t *head;
    size_t size;
} process_list_t;

void process_list_clear(process_list_t *list);
int process_list_build(process_list_t *list, unsigned long mem_total,
    unsigned long uptime);
int process_list_refresh(process_list_t *list, unsigned long mem_total,
    unsigned long uptime);
bool read_process_stat(int pid, process_t *process);
bool read_process_statm(int pid, process_t *process);
bool read_process_status(int pid, process_t *process);
bool read_process_cmdline(int pid, process_t *process);

#endif // !PROCESS_H_
