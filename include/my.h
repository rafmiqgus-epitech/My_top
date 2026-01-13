/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** lib
*/

#ifndef MY_H_
    #define MY_H_
    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <string.h>
    #include <dirent.h>
    #include <ncurses.h>
    #include <time.h>
    #include <utmp.h>
    #include <fcntl.h>
    #define ERROR_CODE 84
    #define SUCCESS_CODE 0

typedef struct cpu_stats_s {
    unsigned long user;
    unsigned long nice;
    unsigned long system;
    unsigned long idle;
    unsigned long iowait;
    unsigned long irq;
    unsigned long softirq;
    unsigned long steal;
} cpu_stats_t;

typedef struct mem_info_s {
    unsigned long mem_total;
    unsigned long mem_free;
    unsigned long buffers;
    unsigned long cached;
    unsigned long swap_total;
    unsigned long swap_free;
    unsigned long mem_available;
} mem_info_t;

typedef struct config_s {
    int delay;
    char *username;
    int max_frames;
} config_t;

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
}process_t;


typedef struct info_s {
    unsigned long uptime;
    double loadavg[3];
    int total_tasks;
    int running_tasks;
    int sleeping_tasks;
    int stopped_tasks;
    int zombie_tasks;
    cpu_stats_t prev_cpu_stats;
    cpu_stats_t curr_cpu_stats;
    mem_info_t mem_info;
    float cpu_user_percent;
    float cpu_system_percent;
    float cpu_idle_percent;
    float cpu_nice_percent;
    float cpu_iowait_percent;
    float cpu_irq_percent;
    float cpu_softirq_percent;
    float cpu_steal_percent;
} info_t;

int my_top(void);
int my_top_with_delay(int delay);
void init_ncurses(int delay);
int handle_refresh(info_t *info);
int username_flag(void);
int frame_flag(void);
int usage(void);
int read_uptime(unsigned long *uptime);
int read_loadavg(double loadavg[3]);
int read_tasks(info_t *info);
int read_stats(cpu_stats_t *stats);
int read_meminfo(info_t *info);
int read_user(void);
int count_user(void);
void format_uptime(unsigned long uptime, char *buffer);
void calculate_cpu_percent(info_t *info);
int display_info(info_t *info);

int my_putchar(char c);
int my_isneg(int nb);
int my_put_nbr(int nb);
void my_swap(int *a, int *b);
int my_putstr(char const *str);
char my_tolower(char c);
int my_strlen(char const *str);
int my_getnbr(char const *str);
char *my_strcpy(char *dest, char const *src);
char *my_strncpy(char *dest, char const *src, int n);
char *my_revstr(char *str);
int my_strcmp(char const *s1, char const *s2);
char *my_strlowcase(char *str);
char *my_strcat(char *dest, char const *src);
char *my_strdup(char const *src);
void my_perror(char *message);

#endif /* MY_H_ */
