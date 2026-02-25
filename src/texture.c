/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman <mdaman@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 10:44:40 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/02 10:46:50 by mdaman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static void	check_texture_path(t_game *game, int i)
{
	if (game->textures[i].texture_paths[0] == NULL)
	{
		printf("Error\nNo path for texture %d\n", i);
		cleanup_game(game);
		exit(1);
	}
}

static void	load_texture_image(t_game *game, int i)
{
	game->textures[i].img = mlx_xpm_file_to_image(game->mlx,
			game->textures[i].texture_paths[0], &game->textures[i].width,
			&game->textures[i].height);
	if (!game->textures[i].img)
	{
		printf("Error\nLoading texture: %s\n",
			game->textures[i].texture_paths[0]);
		cleanup_game(game);
		exit(1);
	}
}

static void	get_texture_data(t_game *game, int i)
{
	game->textures[i].data = mlx_get_data_addr(game->textures[i].img,
			&game->textures[i].bpp, &game->textures[i].size_line,
			&game->textures[i].endian);
	if (!game->textures[i].data)
	{
		printf("Error\nGetting data address for texture %d\n", i);
		cleanup_game(game);
		exit(1);
	}
}

void	init_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		check_texture_path(game, i);
		load_texture_image(game, i);
		get_texture_data(game, i);
		i++;
	}
}
