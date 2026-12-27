NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror
SOURCES = main.c parse.c parse_options.c memory.c operations.c operations_rotate.c operation_utils.c sort_small.c rank.c stack_metrics.c medium_chunks.c sort_medium.c sort_complex.c bench.c bench_format.c
OBJECTS = $(SOURCES:.c=.o)

all: $(NAME)

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re