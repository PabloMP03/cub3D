/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:17:33 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/22 02:30:18 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	movement_inputs(t_player *player, double *pos_x, double *pos_y)
{
	if (player->key_w)
	{
		*pos_x += player->dir_x * player->move_speed;
		*pos_y += player->dir_y * player->move_speed;
	}
	if (player->key_s)
	{
		*pos_x -= player->dir_x * player->move_speed;
		*pos_y -= player->dir_y * player->move_speed;
	}
	if (player->key_a)
	{
		*pos_x += player->dir_y * player->move_speed;
		*pos_y -= player->dir_x * player->move_speed;
	}
	if (player->key_d)
	{
		*pos_x -= player->dir_y * player->move_speed;
		*pos_y += player->dir_x * player->move_speed;
	}
}

static void	apply_movement(t_game *game, double pos_x, double pos_y)
{
	t_player	*player;
	double		target_x;
	double		target_y;
	char		cell;

	player = &game->player;
	target_x = player->position.x / TILE_SIZE + pos_x;
	target_y = player->position.y / TILE_SIZE + pos_y;
	cell = game->grid[(int)(player->position.y / TILE_SIZE)][(int)target_x];
	if (pos_x && cell != '1' && cell != 'D')
		player->position.x += pos_x * TILE_SIZE;
	cell = game->grid[(int)target_y][(int)(player->position.x / TILE_SIZE)];
	if (pos_y && cell != '1' && cell != 'D')
		player->position.y += pos_y * TILE_SIZE;
}

void	handle_movement(t_game *game)
{
	double		pos_x;
	double		pos_y;
	double		turn_rate;
	t_player	*player;

	player = &game->player;
	pos_x = 0;
	pos_y = 0;
	turn_rate = 0;
	movement_inputs(player, &pos_x, &pos_y);
	if (player->key_left)
		turn_rate -= player->turn_rate;
	if (player->key_right)
		turn_rate += player->turn_rate;
	if (turn_rate != 0)
		rotate_player(player, turn_rate);
	if (pos_x != 0 || pos_y != 0)
		apply_movement(game, pos_x, pos_y);
}

void	rotate_player(t_player *player, double turn_rate)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = player->dir_x;
	player->dir_x = player->dir_x * cos(turn_rate)
		- player->dir_y * sin(turn_rate);
	player->dir_y = old_dir_x * sin(turn_rate)
		+ player->dir_y * cos(turn_rate);
	old_plane_x = player->plane_x;
	player->plane_x = player->plane_x * cos(turn_rate)
		- player->plane_y * sin(turn_rate);
	player->plane_y = old_plane_x * sin(turn_rate)
		+ player->plane_y * cos(turn_rate);
}

void	door_state(t_game *game, t_player *player)
{
	int	tx;
	int	ty;

	tx = (int)((player->position.x + player->dir_x * TILE_SIZE * 1.5)
			/ TILE_SIZE);
	ty = (int)((player->position.y + player->dir_y * TILE_SIZE * 1.5)
			/ TILE_SIZE);
	if (tx >= 0 && ty >= 0 && ty < game->map_height && tx < game->map_width)
	{
		if (game->grid[ty][tx] == 'D')
			game->grid[ty][tx] = 'O';
		else if (game->grid[ty][tx] == 'O')
			game->grid[ty][tx] = 'D';
	}
}
