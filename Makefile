##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for organized
##

NAME = my_top
CC = epiclang
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -L. -lmy -lncurses

SCRS_DIR = src
SRCS = src/main.c \
	   src/my_top.c \
	   src/frame.c \
	   src/username.c \
	   src/read_info.c \
	   src/cpu_calc.c \
	   src/mem_info.c \
	   src/display.c 

OBJS_DIR = obj
OBJS = $(SRCS:%.c=$(SCRS_DIR)/%.o)

LIB_DIR = lib/my
LIB = libmy.a

all: $(NAME)

$(NAME): $(LIB) $(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(LDFLAGS)

$(LIB):
	$(MAKE) -C $(LIB_DIR)

$(OBJS_DIR)/%.o: %.c include/*.h
	@mkdir -p $(OBJS_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS_DIR)
	$(MAKE) -C $(LIB_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIB_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
