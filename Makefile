##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Makefile for the my world project
##
CC = epiclang
CFLAGS = -W -Wall -Wextra -Iinclude -g3
LDFLAGS = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

NAME = my_world
SRC = $(shell find src -name "*.c")
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDFLAGS) -lm

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re:	fclean all

%.o: %.c $(HEADERS)
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: all clean fclean re
