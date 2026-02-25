/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman <mdaman@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:10:00 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/07/02 12:18:02 by mdaman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static void	init_config_flags(int *flags)
{
	flags[0] = 0;
	flags[1] = 0;
	flags[2] = 0;
	flags[3] = 0;
	flags[4] = 0;
	flags[5] = 0;
}

static int	check_config_line(char *line, int *flags)
{
	char	*tmp;

	tmp = line;
	while (*tmp == ' ' || *tmp == '\t')
		tmp++;
	if (ft_strncmp(tmp, "NO ", 3) == 0)
		flags[0] = 1;
	else if (ft_strncmp(tmp, "SO ", 3) == 0)
		flags[1] = 1;
	else if (ft_strncmp(tmp, "WE ", 3) == 0)
		flags[2] = 1;
	else if (ft_strncmp(tmp, "EA ", 3) == 0)
		flags[3] = 1;
	else if (tmp[0] == 'F' && (tmp[1] == ' ' || tmp[1] == '\t'))
		flags[4] = 1;
	else if (tmp[0] == 'C' && (tmp[1] == ' ' || tmp[1] == '\t'))
		flags[5] = 1;
	return (0);
}

int	check_map_config(const char *filename)
{
	int		fd;
	char	*line;
	int		flags[6];

	init_config_flags(flags);
	fd = open(filename, O_RDONLY);
	if (fd == -1)
	{
		printf("Error\nCould not open map file: %s\n", filename);
		return (0);
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		if (line[0] != '\0' && line[0] != '\n')
			check_config_line(line, flags);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (flags[0] && flags[1] && flags[2] && flags[3] && flags[4]
		&& flags[5]);
}

int	is_wall_or_space(char c)
{
	return (c == '1' || c == ' ');
}
