/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:39:49 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/23 20:47:59 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_rgb(char **raw, int index)
{
	int	val;

	if (!ft_isdigit(**raw))
		return (ft_printfd(2, "Error\nInvalid RGB format\n"), -1);
	val = ft_atoi(*raw);
	while (ft_isdigit(**raw))
		(*raw)++;
	if (index < 2)
	{
		while (ft_is_space(**raw))
			(*raw)++;
		if (**raw != ',')
			return (ft_printfd(2, "Error\nInvalid color format\n"), -1);
		(*raw)++;
		while (ft_is_space(**raw))
			(*raw)++;
	}
	else
	{
		if (*raw != NULL && **raw != '\0' && !ft_is_space(**raw))
			return (ft_printfd(2, "Error\nExtra characters after color\n"), -1);
	}
	if (val < 0 || val > 255)
		return (ft_printfd(2, "Error\nColor value out of range\n"), -1);
	return (val);
}

int	color_parser(t_game *eng, char *raw)
{
	t_colors	*ref;

	if (*raw == 'F' && !eng->floor.id)
		ref = &eng->floor;
	else if (*raw == 'C' && !eng->ceiling.id)
		ref = &eng->ceiling;
	else
		return (ft_printfd(2, "Error\nUnknown color identifier\n"), -1);
	ref->id = *raw;
	raw++;
	while (ft_is_space(*raw))
		raw++;
	ref->r_code = check_rgb(&raw, 0);
	if (ref->r_code == -1)
		return (-1);
	ref->g_code = check_rgb(&raw, 1);
	if (ref->g_code == -1)
		return (-1);
	ref->b_code = check_rgb(&raw, 2);
	if (ref->b_code == -1)
		return (-1);
	return (0);
}
