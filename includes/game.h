/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 11:30:12 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/07 11:11:54 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
# define GAME_H

# include "libft/libft.h"
# include "minilibx-linux/mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define WIN_WIDTH 1280
# define WIN_HEIGHT 720
# define BLOCK_SIZE 64

# define W 119
# define A 97
# define S 115
# define D 100
# define LEFT 65361
# define RIGHT 65363
# define ESC 65307
# define PLAYER 'N'

# define NORTH 0
# define SOUTH 1
# define EAST 2
# define WEST 3

/*angles are measured in radians not degrees and one full circle is 2*PI
so its being used for the rotation and player movement
example PI / 2 is 90 degrees so our player would be facing up,
Pi = 180 so facing left, etc
You use PI to work with angles in radians.*/
# define PI 3.14159265358979323846

typedef struct s_player
{
	float				x;
	float				y;
	float				angle;

	bool				key_up;
	bool				key_down;
	bool				key_left;
	bool				key_right;

	bool				l_rotate;
	bool				r_rotate;
	struct s_game		*game;
}				t_player;

typedef struct s_texture
{
	void		*img;
	int			width;
	int			height;
	char		*data;
	int			bpp;
	int			size_line;
	int			endian;

	char		*texture_paths[4]; // Paths for textures
}				t_texture;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	void		*img;

	char		*data;
	int			bits_per_pixel;
	int			size_line;
	int			endian;
	int			map_width;
	int			map_height;
	int			floor_color;
	int			ceiling_color;
	bool		floor_color_set;
	bool		ceiling_color_set;
	t_texture	textures[4]; // Assuming 4 textures for walls, floor, ceiling,
	t_player	player;
	char		**map;
}				t_game;

// raycasting.c + dda.c
typedef struct s_dda_result
{
	int		map_x;
	int		map_y;
	float	side_dist_x;
	float	side_dist_y;
	float	delta_dist_x;
	float	delta_dist_y;
	int		step_x;
	int		step_y;
	int		side;
	float	perp_wall_dist;
	float	wall_x;
	float	ray_dir_x;
	float	ray_dir_y;
}				t_dda_result;

typedef struct s_wall_column
{
	t_game		*game;
	t_texture	*tex;
	int			i;
	float		start_y;
	float		end;
	float		height;
	int			tex_x;
}				t_wall_column;

int				init_game(t_game *game, const char *map_path);
int				init_map_data(t_game *game, const char *map_path);
int				map_spawn_point(char **map);
void			init_player(t_player *player, t_game *game);
int				key_press(int keycode, t_player *player);
int				key_release(int keycode, t_player *player);
void			rotate_player(t_player *player);
void			player_movement(t_player *player);
void			my_mlx_pixel_put(t_game *game, int x, int y, int color);
void			draw_square(t_game *game, int pos[2], int size, int color);

int				exit_game(t_game *game);
void			cleanup_game(t_game *game);

char			**get_map_from_file(const char *filename);
void			free_map(char **map);
int				read_map_lines(const char *filename, char **lines);
int				get_max_line_length(char **lines, int row);
int				is_valid_map_line(char *line);
int				get_map_line_length(char **lines, int start, int count);
char			**create_map_array(char **all_lines, int start, int rows,
					int max_len);
void			cleanup_all_lines(char **lines, int count);
int				parse_texture_line(t_game *game, char *line);
int				parse_texture_paths(t_game *game, const char *cub_path);
char			*extract_path_from_line(t_game *game, char *path_start);
int				check_north_texture(t_game *game, char *path);
int				check_south_texture(t_game *game, char *path);
int				check_west_texture(t_game *game, char *path);
int				check_east_texture(t_game *game, char *path);
void			init_textures(t_game *game);
void			parse_colors_from_file(const char *map_path, t_game *game);
int				parse_color_line(const char *line, int *color, t_game *game);
int				rgb_to_int(int r, int g, int b, t_game *game);
char			*skip_whitespace(char *str);
void			handle_color_error(int fd, char *line, t_game *game);
void			check_floor_color(char *line, int color, t_game *game, int fd);
void			check_ceiling_color(char *line, int color, t_game *game,
					int fd);
void			validate_color_line(char *line, int color, t_game *game,
					int fd);
t_dda_result	perform_dda(t_game *game, t_player *player, float ray_dir[2]);
void			draw_wall_column(t_wall_column *col);
int				get_wall_texture_index(int side, float ray_dir_x,
					float ray_dir_y);
void			draw_wall_slice(t_game *game, int i, t_dda_result dda,
					float angles[2]);
void			draw_line(t_player *player, t_game *game,
					float angles[2], int i);
int				check_map_config(const char *filename);
int				check_map_closed(char **map, int height, int width);
int				check_map_content(char **map, int start, int end);
int				check_map_content2(char **map);
int				is_wall_or_space(char c);
int				find_map_start_index(char **map);
int				parse_number(char **str);
int				check_map_end_index(char **map, int begin);
int				check_map_content2(char **map);

#endif