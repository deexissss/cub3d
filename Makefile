NAME = cub3D

CC = cc

OBJ = $(SRC:.c=.o)

CFLAGS = -Werror -Wall -Wextra 

LFLAGS = -L./includes/minilibx-linux -lmlx -lXext -lX11 -lm -lz

INCLUDES = includes/minilibx-linux/libmlx.a includes/libft/libft.a

SRC = src/main.c \
      src/init_game.c \
      src/init_map_data_utils.c \
      src/init_map_data.c \
      src/player.c \
      src/player_utils.c \
      src/map.c \
      src/map_utils.c \
      src/map_parser.c \
      src/map_validation.c \
      src/map_check.c \
      src/map_boundaries.c \
      src/map_boundaries2.c \
      src/texture.c \
      src/texture_parse.c \
      src/texture_checks.c \
      src/raycasting.c \
      src/raycasting_utils.c \
      src/raycasting_dda.c \
      src/exit.c \
      src/colors.c \
      src/colors_utils.c \
      src/color_validation.c \
      
.c.o:
	$(CC) $(FLAG) -c $< -o $@
    
all: $(NAME)

lib:
	cd includes && cd libft && make
    
mlx:
	cd includes && cd minilibx-linux && make
    
$(NAME): lib mlx $(OBJ)
	$(CC) $(SRC) $(CFLAGS) -o $(NAME) $(INCLUDES) $(LFLAGS)
    
clean:
	cd includes && cd minilibx-linux && make clean
	cd includes && cd libft && make clean
	rm -f $(OBJ)
    
fclean: clean
	rm -rf $(NAME)
	cd includes && cd libft && make fclean
    
re: fclean all

.Phony: all re clean fclean

