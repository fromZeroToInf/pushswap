NAME = push_swap

PRINTF_DIR = ft_printf

PRINTF = $(PRINTF_DIR)/libftprintf.a

SRC = \
push_swap.c \
parse_input.c \
stack_fill.c \
stack_get_index.c \
stack_meta_ops.c \
stack_ops.c \
ops_push.c \
ops_swap.c \
ops_rotate.c \
ops_reverse_rotate.c \
stack_is_sorted.c \
simple_sort.c \
complex_sort.c \
stack_to_ranks.c \
stack_print.c \
medium_sort.c \
disorder.c \
adaptive_sort.c \
sort_low.c \
run_strategy.c \
benchmark.c

OBJ = $(SRC:.c=.o)

HEADER = push_swap.h

CC = cc
CFLAGS += -Wall -Werror -Wextra

all: $(NAME)

$(NAME): $(OBJ) $(PRINTF)
	$(CC) $(CFLAGS) $(OBJ) $(PRINTF) -o $@

$(PRINTF):
	$(MAKE) -C $(PRINTF_DIR)

test: $(NAME) $(OBJ) $(PRINTF)
	$(CC) $(CFLAGS) -g $(OBJ) $(PRINTF) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)
	$(MAKE) -C $(PRINTF_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(PRINTF_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
