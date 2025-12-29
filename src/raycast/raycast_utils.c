/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 15:21:21 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/25 13:38:17 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	setup_raycast(t_raycast *rc, t_player *player, t_game *eng)
{
	player->plane_x = 0.66 * -eng->player.dir_y;
	player->plane_y = 0.66 * eng->player.dir_x;
	rc->grid_pos.x = player->position.x / TILE_SIZE;
	rc->grid_pos.y = player->position.y / TILE_SIZE;
}

void	setup_dda(t_raycast *rc, t_player *player, int x)
{
	double	camera_x;

	camera_x = 2 * x / (double)WIN_WIDTH - 1;
	rc->ray_dir_x = player->dir_x + player->plane_x * camera_x;
	rc->ray_dir_y = player->dir_y + player->plane_y * camera_x;
	rc->map_x = (int)rc->grid_pos.x;
	rc->map_y = (int)rc->grid_pos.y;
	if (rc->ray_dir_x == 0)
		rc->delta_dist_x = 1e30;
	else
		rc->delta_dist_x = fabs(1 / rc->ray_dir_x);
	if (rc->ray_dir_y == 0)
		rc->delta_dist_y = 1e30;
	else
		rc->delta_dist_y = fabs(1 / rc->ray_dir_y);
}
