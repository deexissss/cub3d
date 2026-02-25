/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 11:18:10 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/07 09:46:46 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static void	init_game_struct(t_game *game)
{
	int	i;

	ft_memset(game, 0, sizeof(t_game));
	game->floor_color_set = false;
	game->ceiling_color_set = false;
	i = 0;
	while (i < 4)
	{
		game->textures[i].img = NULL;
		game->textures[i].width = 0;
		game->textures[i].height = 0;
		game->textures[i].texture_paths[0] = NULL;
		i++;
	}
}

static int	init_mlx_resources(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (1);
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, "GAME");
	if (!game->win)
		return (1);
	game->img = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!game->img)
		return (1);
	game->data = mlx_get_data_addr(game->img, &game->bits_per_pixel,
			&game->size_line, &game->endian);
	return (0);
}

/*int	init_game(t_game *game, const char *map_path)
{
	init_game_struct(game);
	if (init_map_data(game, map_path))
	{
		cleanup_game(game);
		return (1);
	}
	init_player(&game->player, game);
	parse_colors_from_file(map_path, game);
	parse_texture_paths(game, map_path);
	if (init_mlx_resources(game))
	{
		cleanup_game(game);
		return (1);
	}
	init_textures(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}*/
int	init_game(t_game *game, const char *map_path)
{
	init_game_struct(game);
	if (init_map_data(game, map_path))
	{
		cleanup_game(game);
		return (1);
	}
	init_player(&game->player, game);
	parse_colors_from_file(map_path, game);
	if (parse_texture_paths(game, map_path))
	{
		cleanup_game(game);
		return (1);
	}
	if (init_mlx_resources(game))
	{
		cleanup_game(game);
		return (1);
	}
	init_textures(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}
