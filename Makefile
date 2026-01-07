##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for organized
##

CC = epiclang
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -L. -lmy -lncurses

SRCS = src/main.c \
	   src/my_top.c \
	   src/frame.c \
	   src/delay.c \
	   src/username.c \
	   src/read_info.c \
	   src/cpu_calc.c \
	   src/mem_info.c \
	   src/display.c 

OBJS = $(SRCS:.c=.o)

LIB_DIR = lib/my
LIB = libmy.a
NAME = my_top

all: $(NAME)

$(NAME): $(LIB) $(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(LDFLAGS)

$(LIB):
	$(MAKE) -C $(LIB_DIR)

%.o: %.c include/*.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIB_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIB_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
