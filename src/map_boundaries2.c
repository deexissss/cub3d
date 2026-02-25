/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_boundaries2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 09:35:56 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/07/07 09:59:13 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

int	check_map_content2(char **map)
{
	int	map_start;
	int	map_end;

	map_start = find_map_start_index(map);
	map_end = check_map_end_index(map, map_start);
	if (!check_map_content(map, map_start, map_end))
		return (0);
	return (1);
}
