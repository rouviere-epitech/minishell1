#
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Create a makefile
##

NAME = my_exec

CC	=	epiclang
CFLAGS = -W -Wall -Wextra -Iinclude

SRC 	= 	src/main.c \
		lib/my_isneg.c \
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
		lib/str_to_word_array.c

OBJ = 	$(SRC:.c=.o)

all:	$(NAME)

$(NAME): $(OBJ)
	$(CC) -o $@ $(OBJ)

clean:
	$(RM) $(OBJ)

fclean:		clean
	$(RM) $(NAME)

re:		fclean all

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: all clean fclean re