/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:52:55 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/09 12:13:53 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	pack_rgb(t_colors shade)
{
	return (shade.r_code << 16 | shade.g_code << 8 | shade.b_code);
}

void	start_engine(t_game *eng)
{
	eng->mlx_ptr = mlx_init();
	if (!eng->mlx_ptr)
		handle_error(eng, "Failed to initialize MinilibX\n", 1);
	eng->win_ptr = mlx_new_window(eng->mlx_ptr, WIN_WIDTH, WIN_HEIGHT, "CUB3D");
	if (!eng->win_ptr)
		handle_error(eng, "Failed to open window\n", 1);
	eng->img.img_ptr = mlx_new_image(eng->mlx_ptr, WIN_WIDTH, WIN_HEIGHT);
	if (!eng->img.img_ptr)
		handle_error(eng, "Failed to create image buffer\n", 1);
	eng->img.addr = mlx_get_data_addr(eng->img.img_ptr,
			&eng->img.bits_per_pixel, &eng->img.line_length,
			&eng->img.endian);
	eng->img.width = WIN_WIDTH;
	eng->img.height = WIN_HEIGHT;
	load_textures(eng);
	eng->floor_color = pack_rgb(eng->floor);
	eng->ceiling_color = pack_rgb(eng->ceiling);
	eng->player.move_speed = 0.04;
	eng->player.turn_rate = 0.04;
}

int	input_checker(char *fname)
{
	char	**token;

	token = ft_split(fname, '.');
	if (!token[1] || !ft_str_isalnum(token[0]))
	{
		free_arrays((void **)token);
		return (0);
	}
	if (ft_strncmp(token[1], "cub", 4) == 0)
	{
		free_arrays((void **)token);
		return (1);
	}
	else
	{
		free_arrays((void **)token);
		return (0);
	}
}
