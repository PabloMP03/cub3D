/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:44:45 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/29 20:02:39 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_grid_row(const char *raw)
{
	int	i;
	int	has_map_content;

	has_map_content = 0;
	if (!raw || raw[0] == '\0')
		return (0);
	i = 0;
	while (raw[i])
	{
		if (!ft_strchr(" 01NSEWDO", raw[i]))
		{
			ft_printfd(2, "Error\nDifferent element on grid\n");
			return (0);	
		}
		if (ft_strchr("01NSEWDO", raw[i]))
			has_map_content = 1;
		i++;
	}
	return (has_map_content);
}

static int	has_missing_fields(t_game *eng)
{
	if (!eng->ceiling.id)
		return (1);
	else if (!eng->floor.id)
		return (1);
	else if (!eng->textures.no_path)
		return (1);
	else if (!eng->textures.so_path)
		return (1);
	else if (!eng->textures.we_path)
		return (1);
	else if (!eng->textures.ea_path)
		return (1);
	else
		return (0);
}

int	parse_line(t_game *eng, int fd, char *raw)
{
	int	i;

	i = skip_ws(raw);
	if (i == -1 || raw[i] == '\0')
		return (0);
	if (ft_strchr("FC", raw[i]))
		return (color_parser(eng, raw + i));
	else if (ft_strchr("NSWEDO", raw[i]))
		return (texture_parser(eng, raw + i));
	else if (raw[i] == '1')
	{
		if (has_missing_fields(eng))
		{
			ft_printfd(2, "Error\nMap has to be the last element\n");
			return (-1);
		}
		if (!is_grid_row(raw))
			return (-1);
		if (!parse_map(eng, fd, raw))
			return (-1);
		return (1);
	}
	return (0);
}

static void	read_line(t_game *eng, char *raw, int fd)
{
	char	*clean_line;
	int		ret;

	while (raw)
	{
		clean_line = ft_strtrim(raw, "\n\r");
		free(raw);
		ret = parse_line(eng, fd, clean_line);
		if (ret)
		{
			if (ret == -1)
				fail_and_exit(eng, clean_line, fd);
			free(clean_line);
			break ;
		}
		else
		{
			free(clean_line);
			raw = get_next_line(fd);
		}
	}
}

void	parser(t_game *eng, char *filepath)
{
	int		fd;
	char	*raw;

	fd = open(filepath, O_RDONLY);
	if (fd == -1 || ft_is_directory(filepath))
		return (handle_error(eng, "Opening file failed\n", 1));
	raw = get_next_line(fd);
	if (!raw)
	{
		close(fd);
		handle_error(eng, "Map file is empty\n", 1);
	}
	read_line(eng, raw, fd);
	close(fd);
	if (has_missing_fields(eng))
		handle_error(eng, "File is missing elements\n", 1);
	if (!check_map_exists(eng))
		handle_error(eng, NULL, 1);
	return ;
}
