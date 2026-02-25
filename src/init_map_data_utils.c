/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map_data.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:36:16 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/06/26 15:46:09 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static int	is_spawn_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	is_valid_cell(char c)
{
	return (c == '1' || c == '0');
}

static int	is_valid_spawn_position(char **map, int i, int j, int len)
{
	if (j > 0 && j < len - 1 && i > 0 && map[i + 1] != NULL)
	{
		if (is_valid_cell(map[i - 1][j]) || is_valid_cell(map[i + 1][j])
			|| is_valid_cell(map[i][j - 1]) || is_valid_cell(map[i][j + 1]))
			return (1);
	}
	return (0);
}

static int	check_row_for_spawn(char **map, int i)
{
	int	j;
	int	len;

	j = 0;
	len = ft_strlen(map[i]);
	while (map[i][j])
	{
		if (is_spawn_char(map[i][j]))
		{
			if (is_valid_spawn_position(map, i, j, len))
				return (1);
		}
		j++;
	}
	return (0);
}

int	map_spawn_point(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		if (check_row_for_spawn(map, i))
			return (1);
		i++;
	}
	return (0);
}
