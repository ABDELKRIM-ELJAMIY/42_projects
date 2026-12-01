NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = bench.c \
       ctx.c \
       dispatch.c \
       greedy.c \
       greedy_run.c \
       lis.c \
       main.c \
       ops.c \
       output.c \
       parse.c \
       parse_utils.c \
       rank.c \
       sort_small.c \
       stack_utils.c \
       strat_adaptive.c \
       strat_complex.c \
       strat_medium.c \
       strat_simple.c \
       utils.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
