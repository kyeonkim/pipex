NAME = pipex
LIBFT = ./libft/libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
LIBFT_DIR = libft
SRCS = pipex.c pipex_utils.c pipex_init_and_check.c
OBJS = $(SRCS:.c=.o)

$(NAME) : $(LIBFT) $(OBJS)
	cp $(LIBFT) ./$(NAME)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT)

$(LIBFT) :
	make -C $(LIBFT_DIR) all

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re:
	make fclean
	make all

.PHONY: all clean fclean re
