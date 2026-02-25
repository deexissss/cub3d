/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 11:03:46 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/07 11:08:10 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static char	*allocate_map_row(char *line, int max_len)
{
	char	*row;
	int		len;
	int		j;

	len = 0;
	while (line[len] && line[len] != '\n')
		len++;
	row = malloc(max_len + 1);
	if (!row)
		return (NULL);
	j = 0;
	while (j < max_len)
	{
		if (j < len)
			row[j] = line[j];
		else
			row[j] = ' ';
		j++;
	}
	row[max_len] = '\0';
	return (row);
}

int	is_valid_map_line(char *line)
{
	int	j;

	j = 0;
	while (line[j] && line[j] != '\n')
	{
		if (line[j] != '0' && line[j] != '1' && line[j] != ' '
			&& line[j] != 'N' && line[j] != 'S' && line[j] != 'E'
			&& line[j] != 'W')
			return (0);
		j++;
	}
	if (j == 0)
		return (0);
	return (1);
}

int	get_map_line_length(char **lines, int start, int count)
{
	int	max_len;
	int	i;
	int	len;

	max_len = 0;
	i = 0;
	while (i < count)
	{
		len = 0;
		while (lines[start + i][len] && lines[start + i][len] != '\n')
			len++;
		if (len > max_len)
			max_len = len;
		i++;
	}
	return (max_len);
}

char	**create_map_array(char **all_lines, int start, int rows,
	int max_len)
{
	char	**map;
	int		i;

	map = malloc(sizeof(char *) * (rows + 1));
	if (!map)
		return (NULL);
	i = 0;
	while (i < rows)
	{
		map[i] = allocate_map_row(all_lines[start + i], max_len);
		if (!map[i])
			return (NULL);
		i++;
	}
	map[rows] = NULL;
	return (map);
}

void	cleanup_all_lines(char **lines, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free(lines[i]);
		i++;
	}
}
