/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_validation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 09:53:39 by mdaman & tj      #+#    #+#             */
/*   Updated: 2025/07/07 09:53:39 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

void	handle_color_error(int fd, char *line, t_game *game)
{
	char	*temp_line;

	free(line);
	temp_line = get_next_line(fd);
	while (temp_line != NULL)
	{
		free(temp_line);
		temp_line = get_next_line(fd);
	}
	close(fd);
	cleanup_game(game);
	exit(1);
}

void	check_floor_color(char *line, int color, t_game *game, int fd)
{
	if (game->floor_color_set)
	{
		printf("Error\nDuplicate F (floor) color configuration\n");
		handle_color_error(fd, line, game);
	}
	game->floor_color = color;
	game->floor_color_set = true;
}

void	check_ceiling_color(char *line, int color, t_game *game, int fd)
{
	if (game->ceiling_color_set)
	{
		printf("Error\nDuplicate C (ceiling) color configuration\n");
		handle_color_error(fd, line, game);
	}
	game->ceiling_color = color;
	game->ceiling_color_set = true;
}

void	validate_color_line(char *line, int color, t_game *game, int fd)
{
	if (parse_color_line(line, &color, game))
		handle_color_error(fd, line, game);
	if (line[0] == 'F')
		check_floor_color(line, color, game, fd);
	else if (line[0] == 'C')
		check_ceiling_color(line, color, game, fd);
}
