/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_checks.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 09:53:39 by mdaman & tj      #+#    #+#             */
/*   Updated: 2025/07/07 09:53:39 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

/*void	check_north_texture(t_game *game, char *path)
{
	if (game->textures[NORTH].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate NO texture configuration\n");
		free(path);
		cleanup_game(game);
		exit(1);
	}
	game->textures[NORTH].texture_paths[0] = path;
}

void	check_south_texture(t_game *game, char *path)
{
	if (game->textures[SOUTH].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate SO texture configuration\n");
		free(path);
		cleanup_game(game);
		exit(1);
	}
	game->textures[SOUTH].texture_paths[0] = path;
}

void	check_west_texture(t_game *game, char *path)
{
	if (game->textures[WEST].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate WE texture configuration\n");
		free(path);
		cleanup_game(game);
		exit(1);
	}
	game->textures[WEST].texture_paths[0] = path;
}

void	check_east_texture(t_game *game, char *path)
{
	if (game->textures[EAST].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate EA texture configuration\n");
		free(path);
		cleanup_game(game);
		exit(1);
	}
	game->textures[EAST].texture_paths[0] = path;
}*/
int	check_north_texture(t_game *game, char *path)
{
	if (game->textures[NORTH].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate NO texture configuration\n");
		free(path);
		return (1);
	}
	game->textures[NORTH].texture_paths[0] = path;
	return (0);
}

int	check_south_texture(t_game *game, char *path)
{
	if (game->textures[SOUTH].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate SO texture configuration\n");
		free(path);
		return (1);
	}
	game->textures[SOUTH].texture_paths[0] = path;
	return (0);
}

int	check_west_texture(t_game *game, char *path)
{
	if (game->textures[WEST].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate WE texture configuration\n");
		free(path);
		return (1);
	}
	game->textures[WEST].texture_paths[0] = path;
	return (0);
}

int	check_east_texture(t_game *game, char *path)
{
	if (game->textures[EAST].texture_paths[0] != NULL)
	{
		printf("Error\nDuplicate EA texture configuration\n");
		free(path);
		return (1);
	}
	game->textures[EAST].texture_paths[0] = path;
	return (0);
}
