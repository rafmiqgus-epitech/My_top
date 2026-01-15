/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** lib
*/

#ifndef MY_H_
    #define MY_H_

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
