NAME		= codexion
CC		= cc
CFLAGS		= -Wall -Wextra -Werror -pthread -fsanitize=thread
SRCS		= main.c monitor.c heap.c \
			routine.c parse.c clean.c utils.c
OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
