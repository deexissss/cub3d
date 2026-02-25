/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:00:00 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/06/26 14:58:50 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"
#define MAX_MAP_ROWS 1000

static int	process_line(char *line, char **lines, int *row)
{
	int	len;

	len = 0;
	while (line[len] && line[len] != '\n')
		len++;
	if (len == 0)
	{
		free(line);
		return (0);
	}
	lines[(*row)++] = line;
	return (1);
}

int	read_map_lines(const char *filename, char **lines)
{
	int		fd;
	char	*line;
	int		row;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (-1);
	row = 0;
	line = get_next_line(fd);
	while (line && row < MAX_MAP_ROWS)
	{
		if (process_line(line, lines, &row) == 0)
		{
			line = get_next_line(fd);
			continue ;
		}
		line = get_next_line(fd);
	}
	if (line)
		free(line);
	close(fd);
	return (row);
}

int	get_max_line_length(char **lines, int row)
{
	int	max_len;
	int	i;
	int	len;

	max_len = 0;
	i = 0;
	while (i < row)
	{
		len = 0;
		while (lines[i][len] && lines[i][len] != '\n')
			len++;
		if (len > max_len)
			max_len = len;
		i++;
	}
	return (max_len);
}
