/*
** EPITECH PROJECT, 2026
** cli.h
** File description:
** cli input and parsing header file
*/

#ifndef CLI_H_
    #define CLI_H_

typedef struct config_s {
    float delay;
    char *username;
    int max_frames;
} config_t;

typedef enum {
    PARSE_ERROR = -1,
    PARSE_OK = 0,
    PARSE_HELP = 1,
} parse_status_t;

int parse_args(int argc, char **argv, config_t *cfg);

#endif // !CLI_H_
