/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map_data.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:48:12 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/07/07 10:57:30 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static int	validate_map_file(const char *map_path, t_game *game)
{
	int	fd;

	fd = open(map_path, O_RDONLY);
	if (!fd)
	{
		printf("Error\nFile does not exist.\n");
		cleanup_game(game);
		exit(1);
	}
	close(fd);
	return (0);
}

static int	load_map_from_file(t_game *game, const char *map_path)
{
	game->map = get_map_from_file(map_path);
	if (!game->map)
	{
		printf("Error\nFailed to load map from file\n");
		cleanup_game(game);
		exit(1);
	}
	return (0);
}

static void	calculate_map_dimensions(t_game *game)
{
	int	i;
	int	max_len;
	int	len;

	i = 0;
	max_len = 0;
	while (game->map[i])
	{
		len = strlen(game->map[i]);
		if (len > max_len)
			max_len = len;
		i++;
	}
	game->map_height = i;
	game->map_width = max_len;
}

static int	validate_map_structure(t_game *game, const char *map_path)
{
	if (!check_map_content2(game->map))
	{
		printf("Error\nMap content is not correct\n");
		cleanup_game(game);
		exit(1);
	}
	if (!check_map_config(map_path))
	{
		printf("Error\nMap file is not complete.\n");
		cleanup_game(game);
		exit(1);
	}
	if (!check_map_closed(game->map, game->map_height, game->map_width))
	{
		printf("Error\nMap not closed.\n");
		cleanup_game(game);
		exit(1);
	}
	if (!map_spawn_point(game->map))
	{
		printf("Error\nMap does not have a spawn point\n");
		cleanup_game(game);
		exit(1);
	}
	return (0);
}

int	init_map_data(t_game *game, const char *map_path)
{
	validate_map_file(map_path, game);
	if (load_map_from_file(game, map_path))
		return (1);
	calculate_map_dimensions(game);
	validate_map_structure(game, map_path);
	return (0);
}
