/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 11:27:57 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/07 10:03:33 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

int	rgb_to_int(int r, int g, int b, t_game *game)
{
	int	color;

	(void)game;
	color = (r & 0xFF);
	color = (color << 8) | (g & 0xFF);
	color = (color << 8) | (b & 0xFF);
	return (color);
}

int	value_implement(int *values, char **ptr)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		values[i] = parse_number(ptr);
		if (values[i] < 0 || values[i] > 255)
		{
			printf("Error\nRGB value must be between 0 and 255.\n");
			return (1);
		}
		*ptr = skip_whitespace(*ptr);
		if (i < 2)
		{
			if (**ptr != ',')
			{
				printf("Error\nRGB value must be separated with a ','\n");
				return (1);
			}
			(*ptr)++;
		}
		i++;
	}
	return (0);
}

int	parse_color_line(const char *line, int *color, t_game *game)
{
	int		r;
	int		g;
	int		b;
	char	*ptr;
	int		values[3];

	ptr = (char *)line;
	if (*ptr == 'F' || *ptr == 'C')
		ptr++;
	ptr = skip_whitespace(ptr);
	if (value_implement(values, &ptr))
		return (1);
	r = values[0];
	g = values[1];
	b = values[2];
	*color = rgb_to_int(r, g, b, game);
	return (0);
}

void	check_color_part(char *line, int color, t_game *game, int fd)
{
	if (line[0] == 'F' || line[0] == 'C')
		validate_color_line(line, color, game, fd);
}

void	parse_colors_from_file(const char *map_path, t_game *game)
{
	int		fd;
	char	*line;
	int		color;

	color = 0;
	fd = open(map_path, O_RDONLY);
	if (fd == -1)
	{
		printf("Error\nCould not open map file: %s\n", map_path);
		cleanup_game(game);
		exit(1);
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		check_color_part(line, color, game, fd);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}
