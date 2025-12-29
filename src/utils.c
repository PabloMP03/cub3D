/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:13:49 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/26 09:15:32 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	bind_events(t_game *eng)
{
	mlx_hook(eng->win_ptr, KeyPress, KeyPressMask, keypress, eng);
	mlx_hook(eng->win_ptr, KeyRelease, KeyReleaseMask,
		keyrelease, &eng->player);
	mlx_hook(eng->win_ptr, DestroyNotify, NoEventMask, exit_game, eng);
	mlx_loop_hook(eng->mlx_ptr, render_loop, eng);
}

static void	load_from_path(t_game *eng, t_img *texture, char *path)
{
	texture->img_ptr = mlx_xpm_file_to_image(eng->mlx_ptr, path,
			&texture->width, &texture->height);
	if (!texture->img_ptr)
		handle_error(eng, "Failed to load texture\n", 1);
	texture->addr = mlx_get_data_addr(texture->img_ptr,
			&texture->bits_per_pixel, &texture->line_length, &texture->endian);
}

void	load_textures(t_game *eng)
{
	t_textures	*texture;

	texture = &eng->textures;
	load_from_path(eng, &texture->north, texture->no_path);
	load_from_path(eng, &texture->south, texture->so_path);
	load_from_path(eng, &texture->west, texture->we_path);
	load_from_path(eng, &texture->east, texture->ea_path);
	texture->door_closed.img_ptr = mlx_xpm_file_to_image(eng->mlx_ptr,
			"textures/closed.xpm", &texture->door_closed.width,
			&texture->door_closed.height);
	if (!texture->door_closed.img_ptr)
		handle_error(eng, "Failed to load texture\n", 1);
	texture->door_closed.addr = mlx_get_data_addr(texture->door_closed.img_ptr,
			&texture->door_closed.bits_per_pixel,
			&texture->door_closed.line_length, &texture->door_closed.endian);
	texture->door_open.img_ptr = mlx_xpm_file_to_image(eng->mlx_ptr,
			"textures/open.xpm", &texture->door_open.width,
			&texture->door_open.height);
	if (!texture->door_open.img_ptr)
		handle_error(eng, "Failed to load texture\n", 1);
	texture->door_open.addr = mlx_get_data_addr(texture->door_open.img_ptr,
			&texture->door_open.bits_per_pixel, &texture->door_open.line_length,
			&texture->door_open.endian);
}

void	put_pixel(t_img *img, int x, int y, int shade)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= img->width || y >= img->height)
		return ;
	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = shade;
}

void	handle_error(t_game *eng, char *message, int flag)
{
	ft_putstr_fd("Error\n", STDERR_FILENO);
	if (message)
		ft_putstr_fd(message, STDERR_FILENO);
	clean_eng(eng);
	if (flag)
		exit(EXIT_FAILURE);
	else
		return ;
}
