/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman <mdaman@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 11:14:46 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/02 13:19:02 by mdaman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

void	my_mlx_pixel_put(t_game *game, int x, int y, int color)
{
	int	index;

	if (x < 0 || x >= 1280 || y < 0 || y >= 720)
		return ;
	index = (y * game->size_line + x * (game->bits_per_pixel / 8));
	game->data[index] = color & 0xFF;
	game->data[index + 1] = (color >> 8) & 0xFF;
	game->data[index + 2] = (color >> 16) & 0xFF;
}

void	draw_square(t_game *game, int pos[2], int size, int color)
{
	int	i;
	int	x;
	int	y;

	x = pos[0];
	y = pos[1];
	i = 0;
	while (i < size)
	{
		my_mlx_pixel_put(game, x + i, y, color);
		my_mlx_pixel_put(game, x + i, y + size - 1, color);
		i++;
	}
	i = 0;
	while (i < size)
	{
		my_mlx_pixel_put(game, x, y + i, color);
		my_mlx_pixel_put(game, x + size - 1, y + i, color);
		i++;
	}
}

void	clear_image(t_game *game)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < WIN_HEIGHT)
	{
		if (y < WIN_HEIGHT / 2)
			color = game->ceiling_color;
		else
			color = game->floor_color;
		x = 0;
		while (x < WIN_WIDTH)
		{
			my_mlx_pixel_put(game, x, y, color);
			x++;
		}
		y++;
	}
}

int	draw_loop(t_game *game)
{
	t_player	*player;
	float		fraction;
	float		start_x;
	int			i;
	float		angles[2];

	player = &game->player;
	player_movement(player);
	clear_image(game);
	fraction = PI / 3 / WIN_WIDTH;
	start_x = player->angle - (PI / 6);
	i = 0;
	while (i < WIN_WIDTH)
	{
		angles[0] = start_x;
		angles[1] = player->angle;
		draw_line(player, game, angles, i);
		start_x += fraction;
		i++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;
	int		len;

	if (argc != 2)
	{
		printf("Error\nUsage: %s <map_file>\n", argv[0]);
		return (1);
	}
	len = ft_strlen(argv[1]);
	if (len < 5 || ft_strncmp(argv[1] + len - 4, ".cub", 4) != 0)
	{
		printf("Error\nOnly accept .cub file\n");
		return (1);
	}
	if (init_game(&game, argv[1]))
		return (1);
	mlx_hook(game.win, 2, 1L << 0, key_press, &game.player);
	mlx_hook(game.win, 3, 1L << 1, key_release, &game.player);
	mlx_hook(game.win, 17, 0, exit_game, &game);
	mlx_loop_hook(game.mlx, draw_loop, &game);
	mlx_loop(game.mlx);
	cleanup_game(&game);
	return (0);
}
