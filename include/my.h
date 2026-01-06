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

typedef struct info_s {
    unsigned long uptime;
    double loadavg[3];
    int total_tasks;
    int running_tasks;
    int sleeping_tasks;
    int stopped_tasks;
    int zombie_tasks;
} info_t;

int my_top(void);
int username_flag(void);
int delay_flag(void);
int frame_flag(void);
int usage(void);
int read_uptime(unsigned long *uptime);
int read_loadavg(double loadavg[3]);
int read_tasks(info_t *info);
int count_user(void);
void format_uptime(unsigned long uptime, char *buffer);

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
