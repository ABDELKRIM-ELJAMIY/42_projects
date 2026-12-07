NAME = push_swap
BONUS_NAME = checker

CC		= cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

UTILSDIR = ft_utils
BONUSDIR = bonus
OBJDIR = obj

SRCS = main.c \
			  parser.c \
			  parser_utils.c \
			  parser_flags.c \
			  error.c \
			  stack_utils.c \
			  indexing.c \
			  disorder.c \
			  bench.c \
			  router.c \
			  push.c \
			  swap.c \
			  rotate.c \
			  rev_rotate.c \
			  sort_small.c \
			  sort_simple.c \
			  sort_medium.c \
			  sort_complex.c \
			  start_to_zero.c \
			  $(UTILSDIR)/ft_itoa.c \
			  $(UTILSDIR)/ft_split.c \
			  $(UTILSDIR)/ft_putnbr_fd.c \
			  $(UTILSDIR)/ft_putstr_fd.c \
			  $(UTILSDIR)/ft_strdup.c \
			  $(UTILSDIR)/ft_strlen.c \
			  $(UTILSDIR)/ft_substr.c \
			  $(UTILSDIR)/ft_strcmp.c
			
BONUS_SRCS	= $(BONUSDIR)/checker_bonus.c \
			  $(BONUSDIR)/checker_exec_bonus.c \
			  $(BONUSDIR)/get_next_line_bonus.c \
			  $(BONUSDIR)/get_next_line_utils_bonus.c \
			  parser_utils.c \
			  error.c \
			  stack_utils.c \
			  push.c \
			  swap.c \
			  rotate.c \
			  rev_rotate.c \
			  start_to_zero.c \
			  $(UTILSDIR)/ft_split.c \
			  $(UTILSDIR)/ft_putstr_fd.c \
			  $(UTILSDIR)/ft_strdup.c \
			  $(UTILSDIR)/ft_strlen.c \
			  $(UTILSDIR)/ft_substr.c \
			  $(UTILSDIR)/ft_strcmp.c

OBJS		= $(addprefix $(OBJDIR)/, $(SRCS:.c=.o))
BONUS_OBJS	= $(addprefix $(OBJDIR)/, $(BONUS_SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

$(OBJDIR)/%.o: %.c push_swap.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I. -c $< -o $@

$(OBJDIR)/$(BONUSDIR)/%.o: $(BONUSDIR)/%.c $(BONUSDIR)/checker_bonus.h push_swap.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I. -I$(BONUSDIR) -c $< -o $@

clean:
	$(RM) -r $(OBJDIR)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re