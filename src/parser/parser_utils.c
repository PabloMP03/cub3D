/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:47:43 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/26 09:04:38 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	skip_ws(char *raw)
{
	int	i;

	i = 0;
	while (raw[i])
	{
		if (ft_is_space(raw[i]))
			i++;
		else
			return (i);
	}
	return (-1);
}

void	drain_fd(int fd)
{
	char	*raw;

	raw = get_next_line(fd);
	while (raw)
	{
		free(raw);
		raw = get_next_line(fd);
	}
	close (fd);
}

void	fail_and_exit(t_game *eng, char *clean_line, int fd)
{
	free(clean_line);
	drain_fd(fd);
	clean_eng(eng);
	exit(EXIT_FAILURE);
}
