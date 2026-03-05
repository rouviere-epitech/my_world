##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Create a makefile
##

NAME = my_world

CC	=	epiclang
CFLAGS = -W -Wall -Wextra -Iinclude -g3
LDFLAGS = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

SRC 	= 	lib/my_isneg.c \
		lib/my_put_nbr.c \
		lib/my_putchar.c \
		lib/my_putstr.c \
		lib/my_show_word_array.c \
		lib/my_str_to_int.c \
		lib/my_strcat.c \
		lib/my_strcmp.c \
		lib/my_strcpy.c \
		lib/my_strdup.c \
		lib/my_strlen.c \
		lib/my_strncpy.c \
		lib/my_swap.c \
		src/main.c \
		src/display_functions.c \
		src/screen/game_functions.c \
		src/map/project_iso_point.c \
		src/map/create_map.c \
		src/map/print_map.c \
		src/map/free_functions.c \
		src/map/draw_map.c \
		src/map/create_line.c \
		src/screen/handle_event.c \
		src/map/map_test.c

OBJ = 	$(SRC:.c=.o)
HEADERS = include/my.h

all:	$(NAME)

$(NAME): $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDFLAGS) -lm

clean:
	$(RM) $(OBJ)

fclean:		clean
	$(RM) $(NAME)

re:		fclean all

%.o: %.c $(HEADERS)
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: all clean fclean re