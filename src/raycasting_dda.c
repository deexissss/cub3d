/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_dda.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 11:01:38 by tjehaes           #+#    #+#             */
/*   Updated: 2025/06/26 14:13:32 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static void	setup_dda_steps(t_player *player, t_dda_result *result)
{
	if (result->ray_dir_x < 0)
	{
		result->step_x = -1;
		result->side_dist_x = ((player->x - result->map_x * BLOCK_SIZE)
				/ BLOCK_SIZE) * result->delta_dist_x;
	}
	else
	{
		result->step_x = 1;
		result->side_dist_x = ((result->map_x + 1) * BLOCK_SIZE - player->x)
			/ BLOCK_SIZE * result->delta_dist_x;
	}
	if (result->ray_dir_y < 0)
	{
		result->step_y = -1;
		result->side_dist_y = ((player->y - result->map_y * BLOCK_SIZE)
				/ BLOCK_SIZE) * result->delta_dist_y;
	}
	else
	{
		result->step_y = 1;
		result->side_dist_y = ((result->map_y + 1) * BLOCK_SIZE - player->y)
			/ BLOCK_SIZE * result->delta_dist_y;
	}
}

static void	perform_dda_loop(t_game *game, t_dda_result *result)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (result->side_dist_x < result->side_dist_y)
		{
			result->side_dist_x += result->delta_dist_x;
			result->map_x += result->step_x;
			result->side = 0;
		}
		else
		{
			result->side_dist_y += result->delta_dist_y;
			result->map_y += result->step_y;
			result->side = 1;
		}
		if (result->map_y < 0 || result->map_y >= game->map_height
			|| result->map_x < 0 || result->map_x >= game->map_width
			|| !game->map[result->map_y])
			break ;
		if (game->map[result->map_y][result->map_x] == '1')
			hit = 1;
	}
}

static void	calculate_wall_dist(t_dda_result *result)
{
	if (result->side == 0)
		result->perp_wall_dist = (result->side_dist_x - result->delta_dist_x);
	else
		result->perp_wall_dist = (result->side_dist_y - result->delta_dist_y);
}

static void	calculate_wall_hit(t_player *player, t_dda_result *result)
{
	if (result->side == 0)
		result->wall_x = player->y + result->perp_wall_dist * result->ray_dir_y;
	else
		result->wall_x = player->x + result->perp_wall_dist * result->ray_dir_x;
	result->wall_x = fmod(result->wall_x, BLOCK_SIZE);
}

t_dda_result	perform_dda(t_game *game, t_player *player, float ray_dir[2])
{
	t_dda_result	result;

	ft_memset(&result, 0, sizeof(t_dda_result));
	result.map_x = (int)(player->x / BLOCK_SIZE);
	result.map_y = (int)(player->y / BLOCK_SIZE);
	result.ray_dir_x = ray_dir[0];
	result.ray_dir_y = ray_dir[1];
	result.delta_dist_x = fabs(1.0f / result.ray_dir_x) * BLOCK_SIZE;
	result.delta_dist_y = fabs(1.0f / result.ray_dir_y) * BLOCK_SIZE;
	setup_dda_steps(player, &result);
	perform_dda_loop(game, &result);
	calculate_wall_dist(&result);
	calculate_wall_hit(player, &result);
	return (result);
}
