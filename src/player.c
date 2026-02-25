/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman & tjehaes <mdaman@student.42luxe    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 11:02:22 by tjehaes           #+#    #+#             */
/*   Updated: 2025/07/07 10:31:05 by mdaman & tj      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/game.h"

void	set_player_angle(t_game *game, char direction)
{
	if (direction == 'N')
		game->player.angle = 3 * PI / 2;
	else if (direction == 'S')
		game->player.angle = PI / 2;
	else if (direction == 'E')
		game->player.angle = 0;
	else if (direction == 'W')
		game->player.angle = PI;
}

static void	player_position(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width)
		{
			if (game->map[i][j] == 'N' || game->map[i][j] == 'S'
				|| game->map[i][j] == 'E' || game->map[i][j] == 'W')
			{
				game->player.x = j * BLOCK_SIZE + BLOCK_SIZE / 2;
				game->player.y = i * BLOCK_SIZE + BLOCK_SIZE / 2;
				set_player_angle(game, game->map[i][j]);
				return ;
			}
			j++;
		}
		i++;
	}
}

void	init_player(t_player *player, t_game *game)
{
	player_position(game);
	player->game = game;
	player->key_up = false;
	player->key_down = false;
	player->key_left = false;
	player->key_right = false;
	player->l_rotate = false;
	player->r_rotate = false;
}

void	rotate_player(t_player *player)
{
	float	angle_speed;

	angle_speed = 0.01;
	if (player->l_rotate)
		player->angle -= angle_speed;
	if (player->r_rotate)
		player->angle += angle_speed;
	if (player->angle > 2 * PI)
		player->angle = 0;
	if (player->angle < 0)
		player->angle = 2 * PI;
}
