/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 13:13:07 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/25 01:47:43 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	valid_path(char *raw)
{
	char	**split;
	char	*end;
	int		i;

	if (ft_strchr(raw, '.') == NULL)
		return (-1);
	else
		split = ft_split(raw, '.');
	if (!split || !split[0])
		return (-1);
	if (ft_strncmp(split[1], "xpm", 3) != 0)
		return (free_arrays((void **)split), -1);
	i = 3;
	while (split[1][i])
	{
		if (split[1][i] != '\0' && !ft_is_space(split[1][i]))
			return (free_arrays((void **)split), -1);
		i++;
	}
	end = ft_strrchr(split[0], '/');
	i = 0;
	if (!end[i + 1])
		return (free_arrays((void **)split), -1);
	return (free_arrays((void **)split), 0);
}

static int	exists_path(char *raw)
{
	char	*path;
	char	*clean_path;
	int		fd;

	path = raw;
	while (*path && !ft_is_space(*path))
		path++;
	while (*path && ft_is_space(*path))
		path++;
	clean_path = ft_strtrim(path, " ");
	fd = open(clean_path, O_RDONLY);
	if (fd == -1)
		return (free(clean_path), -1);
	close(fd);
	free(clean_path);
	return (0);
}

static int	assign_path(char *raw, char **target)
{
	char	*clean;

	if (!*target)
	{
		if (valid_path(raw) == -1 || exists_path(raw) == -1)
			return (ft_printfd(2, "Error\nTexture path is not valid\n"), -1);
		raw += 2;
		if (!ft_is_space(*raw))
			return (ft_printfd(2, "Error\nUnknown texture identifier\n"), -1);
		while (ft_is_space(*raw))
			raw++;
		if (*raw == '\0')
			return (ft_printfd(2, "Error\nMissing texture path\n"), -1);
		clean = ft_strtrim(raw, " ");
		*target = ft_strdup(clean);
		free(clean);
		return (0);
	}
	return (ft_printfd(2, "Error\nTexture duplicate\n"), -1);
}

int	texture_parser(t_game *eng, char *raw)
{
	if ((ft_strncmp(raw, "NO", 2) == 0))
		return (assign_path(raw, &eng->textures.no_path));
	else if ((ft_strncmp(raw, "SO", 2) == 0))
		return (assign_path(raw, &eng->textures.so_path));
	else if ((ft_strncmp(raw, "WE", 2) == 0))
		return (assign_path(raw, &eng->textures.we_path));
	else if ((ft_strncmp(raw, "EA", 2) == 0))
		return (assign_path(raw, &eng->textures.ea_path));
	else
		return (ft_printfd(2, "Error\nUnknown texture identifier\n"), -1);
}
