/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:56:14 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/26 09:15:32 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_game	eng;

	if (argc != 2)
	{
		ft_printfd(2, "Error\nExpected: %s <map_file.cub>\n", argv[0]);
		return (1);
	}
	if (!input_checker(argv[1]))
	{
		ft_printfd(2, "Error\nInvalid file extension. Expected .cub\n");
		return (1);
	}
	ft_memset(&eng, 0, sizeof(t_game));
	parser(&eng, argv[1]);
	start_engine(&eng);
	bind_events(&eng);
	mlx_loop(eng.mlx_ptr);
	return (0);
}
