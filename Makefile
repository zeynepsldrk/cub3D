NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iminilibx-linux

SRC = src/main.c \
		src/parser/parser_categorizer.c \
		src/parser/parser_checker.c \
		src/parser/parser_is_map_in_the_end.c \
		lib/ft_strdup.c \
		lib/ft_strlcpy.c \
		lib/ft_strlen.c \
		lib/ft_substr.c \
    
OBJ = $(SRC:.c=.o)

MLX_DIR = minilibx-linux
MLX_LIB = $(MLX_DIR)/libmlx_Linux.a

all: $(MLX_LIB) $(NAME)

$(MLX_LIB):
	@$(MAKE) -C $(MLX_DIR)

$(NAME): $(OBJ) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJ) $(MLX_LIB) -L/usr/lib -lXext -lX11 -lm -lz -o $(NAME)

clean:
	rm -f $(OBJ)
	@$(MAKE) clean -C $(MLX_DIR)

fclean: clean
	rm -f $(NAME)
	@$(MAKE) clean -C $(MLX_DIR)

re: fclean all

.PHONY: all clean fclean re