/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_boundaries.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:20:00 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/07/07 09:36:06 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static int	check_horizontal_borders(char **map, int map_start, int height,
		int width)
{
	int	j;

	j = 0;
	while (j < width)
	{
		if (!is_wall_or_space(map[map_start][j]) || !is_wall_or_space(map[height
				- 1][j]))
			return (0);
		j++;
	}
	return (1);
}

static int	check_vertical_borders(char **map, int map_start, int height,
		int width)
{
	int	i;

	i = map_start + 1;
	while (i < height - 1)
	{
		if (!is_wall_or_space(map[i][0]) || !is_wall_or_space(map[i][width
				- 1]))
			return (0);
		i++;
	}
	return (1);
}

static int	check_inner_spaces(char **map, int map_start, int height, int width)
{
	int	i;
	int	j;

	i = map_start + 1;
	while (i < height - 1)
	{
		j = 1;
		while (j < width - 1)
		{
			if (map[i][j] == '0' || map[i][j] == 'N' || map[i][j] == 'S'
				|| map[i][j] == 'E' || map[i][j] == 'W')
			{
				if (map[i - 1][j] == ' ' || map[i + 1][j] == ' ' || map[i][j
					- 1] == ' ' || map[i][j + 1] == ' ')
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	check_map_content(char **map, int start, int end)
{
	int	i;
	int	j;
	int	spawn_count;

	i = start;
	spawn_count = 0;
	while (map[i] && i <= end)
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || map[i][j] == 'E' || map[i][j] == 'S'
				|| map[i][j] == 'W')
				spawn_count++;
			if (map[i][j] != 'N' && map[i][j] != 'E' && map[i][j] != 'S'
				&& map[i][j] != 'W' && map[i][j] != '0' && map[i][j] != '1'
				&& map[i][j] != ' ')
				return (0);
			j++;
		}
		i++;
	}
	if (spawn_count != 1)
		return (0);
	return (1);
}

int	check_map_closed(char **map, int height, int width)
{
	int	map_start;

	map_start = find_map_start_index(map);
	if (map_start > height - 3)
		return (0);
	if (!check_horizontal_borders(map, map_start, height, width))
		return (0);
	if (!check_vertical_borders(map, map_start, height, width))
		return (0);
	if (!check_inner_spaces(map, map_start, height, width))
		return (0);
	return (1);
}
