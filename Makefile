NAME := codexion

CC := cc

CFLAGS := -Wall -Wextra -Werror -pthread
SRCS := $(wildcard *.c)
OBJ := $(SRCS:.c=.o)

ARGS := 4 300 75 50 50 4 30 fifo

all: $(NAME)

run: $(NAME)
	./$(NAME) $(ARGS)

memcheck:
	valgrind --leak-check=full --show-leak-kinds=all ./$(NAME) $(ARGS)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME) 
clean:
	rm -f $(OBJ) $(NAME)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
.DEFAULT_GOAL := all
