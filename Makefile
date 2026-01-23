##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for organized
##

NAME = my_top
CC = epiclang
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -L./lib -lmy -lncurses

SRCS_DIR = src
SRCS = $(SRCS_DIR)/cli/parse_args.c \
	   $(SRCS_DIR)/core/system.c \
	   $(SRCS_DIR)/core/process.c \
	   $(SRCS_DIR)/core/users.c \
	   $(SRCS_DIR)/frame.c \
	   $(SRCS_DIR)/main.c \
	   $(SRCS_DIR)/my_top.c \
	   $(SRCS_DIR)/procfs/read_system.c \
	   $(SRCS_DIR)/procfs/read_tasks.c \
	   $(SRCS_DIR)/procfs/read_process_stat.c \
	   $(SRCS_DIR)/procfs/read_process_statm.c \
	   $(SRCS_DIR)/procfs/read_process_status.c \
	   $(SRCS_DIR)/procfs/read_process_cmdline.c \
	   $(SRCS_DIR)/ui/draw.c \
	   $(SRCS_DIR)/ui/draw_process.c \
	   $(SRCS_DIR)/ui/ui.c \
	   $(SRCS_DIR)/username.c \
	   $(SRCS_DIR)/util/time.c

OBJS_DIR = obj
OBJS = $(SRCS:$(SRCS_DIR)/%.c=$(OBJS_DIR)/%.o)

LIB_DIR = lib/my
LIB = libmy.a

all: $(NAME)

$(NAME): $(LIB) $(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(LDFLAGS)

$(LIB):
	$(MAKE) -C $(LIB_DIR)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c include/*.h
	@mkdir -p $(OBJS_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS_DIR)
	$(MAKE) -C $(LIB_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIB_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
