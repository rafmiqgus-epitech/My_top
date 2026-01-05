##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for libmy.a
##

CC = epiclang
CFLAGS = -W -Wall -Wextra -I../../include

SRCS = my_putchar.c \
       my_putstr.c \
       my_strlen.c \
       my_strcmp.c \
       my_strcpy.c \
       my_strncpy.c \
       my_strcat.c \
       my_put_nbr.c \
       my_revstr.c \
       my_isneg.c \
       my_strlowcase.c \
       my_swap.c \
       my_strdup.c \
       my_tolower.c \
       my_getnbr.c \
       my_perror.c

       

OBJS = $(SRCS:.c=.o)

NAME = libmy.a
LIB_DIR = ../..

all: $(LIB_DIR)/$(NAME)

$(LIB_DIR)/$(NAME): $(OBJS)
	ar rc $(LIB_DIR)/$(NAME) $(OBJS)
	ranlib $(LIB_DIR)/$(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(LIB_DIR)/$(NAME)

re: fclean all

.PHONY: all clean fclean re
