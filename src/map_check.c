/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:15:00 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/07/07 10:31:05 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == ' ' || c == 'N' || c == 'S' || c == 'E'
		|| c == 'W' || c == '\n');
}

static int	find_first_wall(char **map, int i)
{
	int	j;

	j = 0;
	while (map[i][j])
	{
		if (map[i][j] == '1')
			return (i);
		j++;
	}
	return (-1);
}

int	find_map_start_index(char **map)
{
	int	i;
	int	j;
	int	is_map_line;

	i = 0;
	while (map[i])
	{
		is_map_line = 1;
		j = 0;
		while (map[i][j])
		{
			if (!is_valid_map_char(map[i][j]))
			{
				is_map_line = 0;
				break ;
			}
			j++;
		}
		if (is_map_line && find_first_wall(map, i) != -1)
			return (i);
		i++;
	}
	return (0);
}

/*int	check_map_end_index(char **map, int begin)
{
	int	end;
	int	j;

	end = begin;
	while (map[end] && map[end][0] == '1')
		end++;
	return (end);
}*/
static int	line_starts_with_wall_or_space(char *line)
{
	int	j;

	j = 0;
	while (line[j] && line[j] == ' ')
		j++;
	return (line[j] == '1' || line[j] == '0' || line[j] == 'N' || line[j] == 'S'
		|| line[j] == 'E' || line[j] == 'W');
}

int	check_map_end_index(char **map, int begin)
{
	int	end;

	end = begin;
	while (map[end] && line_starts_with_wall_or_space(map[end]))
		end++;
	return (end);
}
