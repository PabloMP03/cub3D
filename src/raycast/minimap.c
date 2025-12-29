/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 11:00:09 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/25 13:24:37 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	paint_cell(t_game *eng, t_point map, int shade, int unit)
{
	t_point	base;
	t_point	offset;

	base.i = map.i * unit;
	base.j = map.j * unit;
	offset.i = 0;
	while (offset.i < unit)
	{
		offset.j = 0;
		while (offset.j < unit)
		{
			put_pixel(&eng->img,
				base.i + offset.i, base.j + offset.j, shade);
			offset.j++;
		}
		offset.i++;
	}
}

static int	cell_tint(char c)
{
	if (c == '1' || c == 'X')
		return (0x555555);
	else if (c == 'D')
		return (0x964B00);
	else if (c == 'O')
		return (0xCCCCCC);
	return (0x000000);
}

static void	render_minimap(t_game *eng, int unit)
{
	t_point	map;
	char	c;

	map.j = 0;
	while (map.j < eng->map_height)
	{
		map.i = 0;
		while (map.i < eng->map_width)
		{
			c = eng->grid[map.j][map.i];
			paint_cell(eng, map, cell_tint(c), unit);
			map.i++;
		}
		map.j++;
	}
}

static void	paint_player(t_game *eng, int unit)
{
	t_point	p;
	t_point	offset;

	p.i = (int)(eng->player.position.x / TILE_SIZE * unit);
	p.j = (int)(eng->player.position.y / TILE_SIZE * unit);
	offset.i = -2;
	while (offset.i <= 2)
	{
		offset.j = -2;
		while (offset.j <= 2)
		{
			put_pixel(&eng->img, p.i + offset.i, p.j + offset.j, 0xFF0000);
			offset.j++;
		}
		offset.i++;
	}
}

void	draw_minimap(t_game *eng)
{
	int	unit;

	unit = MINIMAP_TILE;
	render_minimap(eng, unit);
	paint_player(eng, unit);
}
