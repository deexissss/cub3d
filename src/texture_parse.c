/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parse.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 10:43:38 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/07 09:58:39 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

char	*extract_path_from_line(t_game *game, char *path_start)
{
	char	*path;
	char	*path_end;
	int		len;

	path_end = path_start;
	while (*path_end && *path_end != ' ' && *path_end != '\t'
		&& *path_end != '\n')
		path_end++;
	len = path_end - path_start;
	path = malloc(len + 1);
	if (!path)
	{
		printf("Error\nMemory allocation failed\n");
		cleanup_game(game);
		exit(1);
	}
	ft_strncpy(path, path_start, len);
	path[len] = '\0';
	return (path);
}

int	parse_texture_line2(t_game *game, char *path_start, char *line)
{
	char	*path;

	path = extract_path_from_line(game, path_start);
	if (ft_strncmp(line, "NO ", 3) == 0)
		return (check_north_texture(game, path));
	else if (ft_strncmp(line, "SO ", 3) == 0)
		return (check_south_texture(game, path));
	else if (ft_strncmp(line, "WE ", 3) == 0)
		return (check_west_texture(game, path));
	else if (ft_strncmp(line, "EA ", 3) == 0)
		return (check_east_texture(game, path));
	else
	{
		free(path);
		return (0);
	}
}

int	parse_texture_line(t_game *game, char *line)
{
	char	*path_start;

	while (*line == ' ' || *line == '\t')
		line++;
	if (ft_strncmp(line, "NO ", 3) == 0)
		path_start = line + 3;
	else if (ft_strncmp(line, "SO ", 3) == 0)
		path_start = line + 3;
	else if (ft_strncmp(line, "WE ", 3) == 0)
		path_start = line + 3;
	else if (ft_strncmp(line, "EA ", 3) == 0)
		path_start = line + 3;
	else
		return (0);
	path_start = skip_whitespace(path_start);
	return (parse_texture_line2(game, path_start, line));
}

static int	process_texture_file_lines(t_game *game, int fd)
{
	char	*line;
	int		result;

	line = get_next_line(fd);
	while (line != NULL)
	{
		result = 0;
		if (line[0] == 'N' || line[0] == 'S' || line[0] == 'W'
			|| line[0] == 'E')
			result = parse_texture_line(game, line);
		free(line);
		if (result != 0)
		{
			line = get_next_line(fd);
			while (line != NULL)
			{
				free(line);
				line = get_next_line(fd);
			}
			return (result);
		}
		line = get_next_line(fd);
	}
	return (0);
}

int	parse_texture_paths(t_game *game, const char *cub_path)
{
	int	fd;
	int	i;
	int	result;

	i = 0;
	while (i < 4)
	{
		game->textures[i].texture_paths[0] = NULL;
		i++;
	}
	fd = open(cub_path, O_RDONLY);
	if (fd == -1)
	{
		printf("Error\nCould not open map file: %s\n", cub_path);
		return (1);
	}
	result = process_texture_file_lines(game, fd);
	close(fd);
	return (result);
}
