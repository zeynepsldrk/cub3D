NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude

SRC = src/main.c \
		src/parser/error_free.c \
		src/parser/extract_map_utils.c \
		src/parser/free_map.c \
		src/parser/map_checker_utils.c \
		src/parser/parse_categorizer.c \
		src/parser/parser_checker.c \
		src/parser/parser_error.c \
		src/parser/parser_is_map_in_the_end.c \
		src/parser/texture_and_color.c \
		lib/ft_is_empty_line.c \
		lib/ft_is_player_char.c \
		lib/ft_is_valid_map_char.c \
		lib/ft_isspace.c \
		lib/ft_is_map_start.c \
		lib/ft_line_length.c \
		lib/ft_strdup.c \
		lib/ft_strlcpy.c \
		lib/ft_strlen.c \
		lib/ft_strncmp.c
    
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re