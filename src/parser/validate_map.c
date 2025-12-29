/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   val_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:17:10 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/25 01:51:41 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	verify_bordering(t_game *eng, t_point pos)
{
	t_point	dir;
	t_point	new_pos;

	dir.i = -1;
	while (dir.i <= 1)
	{
		dir.j = -1;
		while (dir.j <= 1)
		{
			if (dir.i != 0 || dir.j != 0)
			{
				new_pos.i = pos.i + dir.i;
				new_pos.j = pos.j + dir.j;
				if (new_pos.i < 0 || new_pos.i >= eng->map_height
					|| new_pos.j < 0 || new_pos.j >= eng->map_width)
					return (0);
				if (eng->grid[new_pos.i][new_pos.j] == 'X')
					return (0);
			}
			dir.j++;
		}
		dir.i++;
	}
	return (1);
}

static int	map_closed(t_game *eng)
{
	t_point	pos;

	pos.i = 0;
	while (pos.i < eng->map_height)
	{
		pos.j = 0;
		while (pos.j < eng->map_width)
		{
			if (eng->grid[pos.i][pos.j] == '0'
				|| ft_strchr("NSWEOD", eng->grid[pos.i][pos.j]))
			{
				if (!verify_bordering(eng, pos))
					return (0);
			}
			pos.j++;
		}
		pos.i++;
	}
	return (1);
}

static int	check_players(int player_count)
{
	if (player_count == 0)
	{
		ft_printfd(2, "Error\nPlayer starting position not found\n");
		return (0);
	}
	if (player_count > 1)
	{
		ft_printfd(2, "Error\nMany players in starting positions\n");
		return (0);
	}
	return (1);
}

static int	inspect_cell(t_game *eng, t_point *p, int *player_count)
{
	if (!ft_strchr("01NSWEXDO", eng->grid[p->i][p->j]))
	{
		ft_printfd(2, "Error\n");
		ft_printfd(2, "Invalid char '%c' in map\n", eng->grid[p->i][p->j]);
		return (0);
	}
	if (ft_strchr("NSWE", eng->grid[p->i][p->j]))
	{
		(*player_count)++;
		if (*player_count == 1)
		{
			eng->player.position.x = p->j * TILE_SIZE + TILE_SIZE / 2;
			eng->player.position.y = p->i * TILE_SIZE + TILE_SIZE / 2;
			set_facing(eng, p->i, p->j);
		}
	}
	return (1);
}

int	val_map(t_game *eng)
{
	t_point	pos;
	int		player_count;

	pos.i = 0;
	player_count = 0;
	while (pos.i < eng->map_height)
	{
		pos.j = 0;
		while (pos.j < eng->map_width)
		{
			if (!inspect_cell(eng, &pos, &player_count))
				return (0);
			pos.j++;
		}
		pos.i++;
	}
	if (!check_players(player_count))
		return (0);
	if (!map_closed(eng))
	{
		ft_printfd(2, "Error\nMap is not closed\n");
		return (0);
	}
	return (1);
}
