/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:42:08 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/23 20:35:34 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	align_row(char *dest, const char *src, int width)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(src);
	while (i < len && i < width)
	{
		dest[i] = src[i];
		i++;
	}
	while (i < width)
	{
		dest[i] = 'X';
		i++;
	}
	dest[i] = '\0';
}

void	set_facing(t_game *eng, int row, int col)
{
	if (eng->grid[row][col] == 'N')
	{
		eng->player.dir_x = 0;
		eng->player.dir_y = -1;
	}
	else if (eng->grid[row][col] == 'S')
	{
		eng->player.dir_x = 0;
		eng->player.dir_y = 1;
	}
	else if (eng->grid[row][col] == 'W')
	{
		eng->player.dir_x = -1;
		eng->player.dir_y = 0;
	}
	else
	{
		eng->player.dir_x = 1;
		eng->player.dir_y = 0;
	}
}

int	check_map_exists(t_game *eng)
{
	if (!eng->grid || eng->map_height <= 0 || eng->map_width <= 0)
	{
		ft_printfd(2, "Error\nMap is missing or empty\n");
		return (0);
	}
	return (1);
}
