NAME = pipex
LIBFT = ./libft/libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
LIBFT_DIR = libft
SRCS = pipex.c pipex_utils.c pipex_init_and_check.c
BONUS = pipex_bonus.c pipex_utils_bonus.c pipex_init_and_check_bonus.c\
		get_next_line.c get_next_line_utils.c
OBJS = $(SRCS:.c=.o)
OBJS_BONUS = $(BONUS:.c=.o)

all bonus: $(LIBFT)
	rm -f all bonus $(NAME)
	cp $(LIBFT) ./$(NAME)
	$(CC) $(CFLAGS) -o $(NAME) $(LIBFT) $^
	touch $@

$(LIBFT) :
	make -C $(LIBFT_DIR) all

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(OBJS)

bonus: $(OBJS_BONUS)

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS) $(OBJS_BONUS)
	rm -f all bonus

fclean:
	make -C $(LIBFT_DIR) fclean
	make clean
	rm -f $(NAME)

re:
	make fclean
	make all

.PHONY: clean fclean re
