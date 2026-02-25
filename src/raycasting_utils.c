/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 14:12:27 by mdaman & tj       #+#    #+#             */
/*   Updated: 2025/06/26 14:13:02 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

static t_wall_column	init_wall_column(t_game *game, int i, t_dda_result dda,
		float angles[2])
{
	t_wall_column	col;
	float			corrected_dist;
	float			height;
	float			ray_angle;
	float			player_dir;

	ray_angle = angles[0];
	player_dir = angles[1];
	corrected_dist = dda.perp_wall_dist * cos(ray_angle - player_dir);
	if (corrected_dist < 0.1f)
		corrected_dist = 0.1f;
	height = (WIN_HEIGHT * BLOCK_SIZE) / corrected_dist;
	if (height > WIN_HEIGHT * 10)
		height = WIN_HEIGHT * 10;
	col.game = game;
	col.i = i;
	col.height = height;
	col.start_y = (WIN_HEIGHT / 2) - (height / 2);
	col.end = col.start_y + height;
	return (col);
}

static int	get_texture_x(t_dda_result dda, t_texture *tex)
{
	int	tex_x;

	tex_x = (int)(dda.wall_x * tex->width / BLOCK_SIZE);
	if (dda.side == 0 && dda.ray_dir_x < 0)
		tex_x = tex->width - tex_x - 1;
	if (dda.side == 1 && dda.ray_dir_y < 0)
		tex_x = tex->width - tex_x - 1;
	return (tex_x);
}

void	draw_wall_slice(t_game *game, int i, t_dda_result dda, float angles[2])
{
	t_wall_column	col;
	int				tex_idx;
	t_texture		*tex;

	col = init_wall_column(game, i, dda, angles);
	tex_idx = get_wall_texture_index(dda.side, dda.ray_dir_x, dda.ray_dir_y);
	tex = &game->textures[tex_idx];
	col.tex = tex;
	col.tex_x = get_texture_x(dda, tex);
	draw_wall_column(&col);
}
