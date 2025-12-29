/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:58:34 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/25 01:56:59 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	build_grid(t_game *eng, t_list *line_list, int width, int height)
{
	int		y;
	t_list	*node;

	node = line_list;
	eng->grid = malloc(sizeof(char *) * height);
	if (!eng->grid)
		return (0);
	y = 0;
	while (node && y < height)
	{
		eng->grid[y] = malloc(sizeof(char) * (width + 1));
		if (!eng->grid[y])
		{
			while (y > 0)
			{
				free(eng->grid[y]);
				y--;
			}
			return (free(eng->grid), 0);
		}
		align_row(eng->grid[y], node->content, width);
		y++;
		node = node->next;
	}
	return (1);
}

static char	*replace_spaces(const char *raw)
{
	int		i;
	int		len;
	char	*buffer;

	len = ft_strlen(raw);
	buffer = malloc(len + 1);
	if (!buffer)
		return (NULL);
	i = 0;
	while (i < len)
	{
		if (raw[i] == ' ')
			buffer[i] = 'X';
		else
			buffer[i] = raw[i];
		i++;
	}
	buffer[i] = '\0';
	return (buffer);
}

static int	process_map_line(t_list **line_list, char *raw, int *map_width)
{
	char	*clean_line;

	clean_line = ft_strtrim(raw, "\n\r");
	free(raw);
	if (!*clean_line)
	{
		free(clean_line);
		ft_lstclear(line_list, free);
		ft_printfd(2, "Error\nMap has an empty raw\n");
		return (0);
	}
	ft_lstadd_back(line_list, ft_lstnew(replace_spaces(clean_line)));
	*map_width = ft_max(*map_width, (int)ft_strlen(clean_line));
	free(clean_line);
	return (1);
}

static int	load_line_list(int fd, t_list **line_list, int *map_width)
{
	char	*raw;

	raw = get_next_line(fd);
	while (raw)
	{
		if (!process_map_line(line_list, raw, map_width))
			return (0);
		raw = get_next_line(fd);
	}
	return (1);
}

int	parse_map(t_game *eng, int fd, char *raw)
{
	t_list	*line_list;

	line_list = NULL;
	eng->map_width = (int)ft_strlen(raw);
	ft_lstadd_back(&line_list, ft_lstnew(replace_spaces(raw)));
	if (!load_line_list(fd, &line_list, &eng->map_width))
		return (0);
	eng->map_height = ft_lstsize(line_list);
	if (!build_grid(eng, line_list, eng->map_width, eng->map_height))
	{
		ft_lstclear(&line_list, free);
		return (0);
	}
	ft_lstclear(&line_list, free);
	return (val_map(eng));
}
