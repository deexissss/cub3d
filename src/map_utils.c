/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 10:59:29 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/07/07 11:10:01 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static int	count_map_rows(char **all_lines, int start, int total_rows)
{
	int	map_rows;
	int	i;

	map_rows = 0;
	i = start;
	while (i < total_rows && all_lines[i])
	{
		if (is_valid_map_line(all_lines[i]))
			map_rows++;
		else
			break ;
		i++;
	}
	return (map_rows);
}

static int	process_map_data(const char *filename, char **all_lines,
		int *map_start, int *total_rows)
{
	*total_rows = read_map_lines(filename, all_lines);
	if (*total_rows <= 0)
		return (0);
	*map_start = find_map_start_index(all_lines);
	return (1);
}

static char	**build_final_map(char **all_lines, int start, int rows)
{
	char	**map;
	int		max_len;

	if (rows == 0)
		return (NULL);
	max_len = get_map_line_length(all_lines, start, rows);
	map = create_map_array(all_lines, start, rows, max_len);
	return (map);
}

char	**get_map_from_file(const char *filename)
{
	char	*all_lines[1000];
	char	**map;
	int		total_rows;
	int		map_start;
	int		map_rows;

	if (!process_map_data(filename, all_lines, &map_start, &total_rows))
		return (NULL);
	map_rows = count_map_rows(all_lines, map_start, total_rows);
	map = build_final_map(all_lines, map_start, map_rows);
	cleanup_all_lines(all_lines, total_rows);
	return (map);
}
