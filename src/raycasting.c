/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 10:45:22 by tjehaes           #+#    #+#             */
/*   Updated: 2025/06/26 15:17:31 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

int	get_wall_texture_index(int side, float ray_dir_x, float ray_dir_y)
{
	if (side == 0)
	{
		if (ray_dir_x > 0)
			return (EAST);
		else
			return (WEST);
	}
	else
	{
		if (ray_dir_y > 0)
			return (SOUTH);
		else
			return (NORTH);
	}
}

static void	draw_wall_pixels(t_wall_column *col, int start, int end)
{
	int	tex_y;
	int	tex_index;
	int	color;
	int	y;
	int	d;

	y = start;
	while (y < end)
	{
		d = y * 256 - WIN_HEIGHT * 128 + col->height * 128;
		tex_y = ((d * col->tex->height) / (int)col->height) / 256;
		if (tex_y < 0)
			tex_y = 0;
		if (tex_y >= col->tex->height)
			tex_y = col->tex->height - 1;
		if (col->tex_x < 0)
			col->tex_x = 0;
		if (col->tex_x >= col->tex->width)
			col->tex_x = col->tex->width - 1;
		tex_index = (tex_y * col->tex->size_line) + (col->tex_x * (col->tex->bpp
					/ 8));
		color = *(int *)(col->tex->data + tex_index);
		my_mlx_pixel_put(col->game, col->i, y, color);
		y++;
	}
}

void	draw_wall_column(t_wall_column *col)
{
	int	start;
	int	end;

	start = (int)col->start_y;
	end = (int)col->end;
	if (start < 0)
		start = 0;
	if (end > WIN_HEIGHT)
		end = WIN_HEIGHT;
	draw_wall_pixels(col, start, end);
}

void	draw_line(t_player *player, t_game *game, float angles[2], int i)
{
	float			ray_dir[2];
	t_dda_result	dda;
	float			wall_angles[2];

	ray_dir[0] = cos(angles[0]);
	ray_dir[1] = sin(angles[0]);
	dda = perform_dda(game, player, ray_dir);
	wall_angles[0] = angles[0];
	wall_angles[1] = angles[1];
	draw_wall_slice(game, i, dda, wall_angles);
}
