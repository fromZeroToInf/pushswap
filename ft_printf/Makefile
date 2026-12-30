NAME = libftprintf.a

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

SRC= \
ft_printf.c	\
ft_printf_read_fmt.c	\
ft_printf_helper.c	\
ft_printf_helper_xdiu.c	\
ft_printf_helper_csp.c	\
ft_printf_parser.c \
ft_printf_parser1.c \
ft_printf_parser2.c \
ft_printf_parser3.c \
ft_printf_parser4.c \
ft_printf_parser5.c

OBJ = $(SRC:.c=.o)

SRC_BONUS = $(SRC:.c=_bonus.c)
OBJ_BONUS = $(SRC_BONUS:.c=.o)
HEADER_BONUS = ft_printf_bonus.h

CC = cc
CFLAGS += -Wall -Werror -Wextra

HEADER = ft_printf.h

all: $(NAME)

bonus: .bonus

.bonus: $(OBJ_BONUS) $(LIBFT)
	cp $(LIBFT) $(NAME)
	ar rcs $(NAME) $(OBJ_BONUS)
	touch .bonus

$(NAME): $(OBJ) $(LIBFT)
	rm -f .bonus
	cp $(LIBFT) $(NAME)
	ar rcs $(NAME) $(OBJ)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c $(HEADER) $(HEADER_BONUS) $(LIBFT_DIR)/libft.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ) $(OBJ_BONUS) .bonus
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -rf $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re
