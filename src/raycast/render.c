/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:04:47 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/25 14:28:08 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	print_floor(t_game *eng)
{
	int	col;
	int	row;

	row = 0;
	while (row < WIN_HEIGHT / 2)
	{
		col = 0;
		while (col < WIN_WIDTH)
		{
			put_pixel(&eng->img, col, row, eng->ceiling_color);
			col++;
		}
		row++;
	}
	row = WIN_HEIGHT / 2;
	while (row < WIN_HEIGHT)
	{
		col = 0;
		while (col < WIN_WIDTH)
		{
			put_pixel(&eng->img, col, row, eng->floor_color);
			col++;
		}
		row++;
	}
}

int	get_texture(t_img *tex, int x, int y)
{
	char	*pixel;

	if (x < 0 || x >= tex->width || y < 0 || y >= tex->height)
		return (0);
	pixel = tex->addr + (y * tex->line_length + x
			* (tex->bits_per_pixel / 8));
	return (*(int *)pixel);
}

int	render_loop(t_game *eng)
{
	handle_movement(eng);
	print_floor(eng);
	raycast(eng, 0);
	draw_minimap(eng);
	mlx_put_image_to_window(eng->mlx_ptr, eng->win_ptr,
		eng->img.img_ptr, 0, 0);
	return (0);
}
