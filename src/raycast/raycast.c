/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:08:16 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/01 11:46:13 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	find_wall(t_raycast *rc, t_game *eng,
	int *step_x, int *step_y)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		if (rc->side_dist_x < rc->side_dist_y)
		{
			rc->side_dist_x += rc->delta_dist_x;
			rc->map_x += *step_x;
			rc->side = 0;
		}
		else
		{
			rc->side_dist_y += rc->delta_dist_y;
			rc->map_y += *step_y;
			rc->side = 1;
		}
		if (eng->grid[rc->map_y][rc->map_x] == '1'
				|| eng->grid[rc->map_y][rc->map_x] == 'D'
				|| eng->grid[rc->map_y][rc->map_x] == 'O')
			hit = 1;
	}
}

static void	run_dda(t_raycast *rc, t_game *eng)
{
	int	step_x;
	int	step_y;

	if (rc->ray_dir_x < 0)
	{
		step_x = -1;
		rc->side_dist_x = (rc->grid_pos.x - rc->map_x) * rc->delta_dist_x;
	}
	else
	{
		step_x = 1;
		rc->side_dist_x = (rc->map_x + 1.0 - rc->grid_pos.x) * rc->delta_dist_x;
	}
	if (rc->ray_dir_y < 0)
	{
		step_y = -1;
		rc->side_dist_y = (rc->grid_pos.y - rc->map_y) * rc->delta_dist_y;
	}
	else
	{
		step_y = 1;
		rc->side_dist_y = (rc->map_y + 1.0 - rc->grid_pos.y) * rc->delta_dist_y;
	}
	find_wall(rc, eng, &step_x, &step_y);
}

static double	print_wall(t_raycast *rc)
{
	double	wall_x;

	if (rc->side == 0)
		rc->perp_wall_dist = rc->side_dist_x - rc->delta_dist_x;
	else
		rc->perp_wall_dist = rc->side_dist_y - rc->delta_dist_y;
	if (rc->perp_wall_dist < 0.0001)
		rc->perp_wall_dist = 0.0001;
	rc->line_height = (int)(WIN_HEIGHT / rc->perp_wall_dist);
	rc->draw_start = -rc->line_height / 2 + WIN_HEIGHT / 2;
	if (rc->draw_start < 0)
		rc->draw_start = 0;
	rc->draw_end = rc->line_height / 2 + WIN_HEIGHT / 2;
	if (rc->draw_end >= WIN_HEIGHT)
		rc->draw_end = WIN_HEIGHT;
	if (rc->side == 0)
		wall_x = rc->grid_pos.y + rc->perp_wall_dist
			* rc->ray_dir_y;
	else
		wall_x = rc->grid_pos.x + rc->perp_wall_dist
			* rc->ray_dir_x;
	wall_x -= floor(wall_x);
	return (wall_x);
}

static void	assign_texture(t_raycast *rc, t_game *eng, double wall_x)
{
	if (eng->grid[rc->map_y][rc->map_x] == 'D')
		rc->current_tex = eng->textures.door_closed;
	else if (eng->grid[rc->map_y][rc->map_x] == 'O')
		rc->current_tex = eng->textures.door_open;
	else if (rc->side == 1)
	{
		if (rc->ray_dir_y > 0)
			rc->current_tex = eng->textures.south;
		else
			rc->current_tex = eng->textures.north;
	}
	else
	{
		if (rc->ray_dir_x > 0)
			rc->current_tex = eng->textures.east;
		else
			rc->current_tex = eng->textures.west;
	}
	rc->tex_x = (int)(wall_x * (double)rc->current_tex.width);
	if ((rc->side == 0 && rc->ray_dir_x < 0)
		|| (rc->side == 1 && rc->ray_dir_y > 0))
		rc->tex_x = rc->current_tex.width - rc->tex_x - 1;
	rc->step = 1.0 * rc->current_tex.height / rc->line_height;
	rc->tex_pos = (rc->draw_start - WIN_HEIGHT / 2
			+ rc->line_height / 2) * rc->step;
}

void	raycast(t_game *eng, int shade)
{
	t_player	*player;
	t_raycast	*rc;
	int			x;
	int			y;
	double		wall_x;

	player = &eng->player;
	rc = &eng->raycast;
	setup_raycast(rc, player, eng);
	x = 0;
	while (x++ < WIN_WIDTH)
	{
		setup_dda(rc, player, x);
		run_dda(rc, eng);
		wall_x = print_wall(rc);
		assign_texture(rc, eng, wall_x);
		y = rc->draw_start;
		while (y++ < rc->draw_end)
		{
			rc->tex_y = (int)rc->tex_pos & (rc->current_tex.height - 1);
			rc->tex_pos += rc->step;
			shade = get_texture(&rc->current_tex, rc->tex_x, rc->tex_y);
			put_pixel(&eng->img, x, y, shade);
		}
	}
}
