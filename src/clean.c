/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:37:57 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/26 09:04:38 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	free_map(t_game *eng)
{
	int	i;

	if (eng->grid)
	{
		i = 0;
		while (i < eng->map_height)
		{
			if (eng->grid[i])
				free(eng->grid[i]);
			i++;
		}
		free(eng->grid);
		eng->grid = NULL;
	}
}

static void	clean_textures(t_game *eng)
{
	if (eng->textures.no_path)
		free(eng->textures.no_path);
	if (eng->textures.so_path)
		free(eng->textures.so_path);
	if (eng->textures.we_path)
		free(eng->textures.we_path);
	if (eng->textures.ea_path)
		free(eng->textures.ea_path);
	if (eng->textures.north.img_ptr)
		mlx_destroy_image(eng->mlx_ptr, eng->textures.north.img_ptr);
	if (eng->textures.south.img_ptr)
		mlx_destroy_image(eng->mlx_ptr, eng->textures.south.img_ptr);
	if (eng->textures.west.img_ptr)
		mlx_destroy_image(eng->mlx_ptr, eng->textures.west.img_ptr);
	if (eng->textures.east.img_ptr)
		mlx_destroy_image(eng->mlx_ptr, eng->textures.east.img_ptr);
	if (eng->textures.door_open.img_ptr)
		mlx_destroy_image(eng->mlx_ptr, eng->textures.door_open.img_ptr);
	if (eng->textures.door_closed.img_ptr)
		mlx_destroy_image(eng->mlx_ptr, eng->textures.door_closed.img_ptr);
}

void	clean_eng(t_game *eng)
{
	if (!eng)
		return ;
	free_map(eng);
	if (eng->img.img_ptr)
		mlx_destroy_image(eng->mlx_ptr, eng->img.img_ptr);
	clean_textures(eng);
	if (eng->win_ptr)
		mlx_destroy_window(eng->mlx_ptr, eng->win_ptr);
	if (eng->mlx_ptr)
	{
		mlx_destroy_display(eng->mlx_ptr);
		free(eng->mlx_ptr);
	}
}
