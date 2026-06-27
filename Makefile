NAME		= codexion
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
SRCS		= main.c monitor.c heap.c heap_2.c take_dongles.c logs.c \
			routine.c parse.c clean.c utils.c init.c init_2.c request_release.c sleep.c
OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re

.SECONDARY: $(OBJS)
