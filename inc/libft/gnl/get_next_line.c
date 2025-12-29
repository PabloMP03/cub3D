/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:40:32 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/09/27 12:40:32 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_join_free(char *buffer, char *tmp)
{
	char	*new;

	new = ft_strjoin_gnl(buffer, tmp);
	if (!new)
		return (free(tmp), free(buffer), NULL);
	free(buffer);
	return (new);
}

char	*ft_read_file(int fd, char	*buffer)
{
	char	*tmp;
	ssize_t	bytes_read;

	if (!buffer)
		buffer = ft_calloc(1, 1);
	tmp = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	if (!tmp)
		return (free(buffer), NULL);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, tmp, BUFFER_SIZE * sizeof(char));
		if (bytes_read == -1)
			return (free(tmp), free(buffer), NULL);
		tmp[bytes_read] = '\0';
		buffer = ft_join_free(buffer, tmp);
		if (ft_strchr(tmp, '\n'))
			break ;
	}
	return (free(tmp), buffer);
}

char	*ft_extract_line(char *buffer)
{
	char	*str;
	int		size;
	int		i;

	i = 0;
	if (!buffer[i])
		return (NULL);
	size = ft_strlen_gnl(buffer, '\n');
	str = ft_calloc(size + 2, sizeof(char));
	if (!str)
		return (NULL);
	while (i < size)
	{
		str[i] = buffer[i];
		i++;
	}
	if (buffer[i] == '\n')
		str[i++] = '\n';
	str[i] = '\0';
	return (str);
}

char	*ft_next_line(char *buffer)
{
	char	*str;
	int		i;
	int		j;

	i = ft_strlen_gnl(buffer, '\n');
	if (!buffer[i])
		return (free(buffer), NULL);
	str = ft_calloc((ft_strlen_gnl(buffer, '\0') - i + 1), sizeof(char));
	i += 1;
	j = 0;
	while (buffer[i])
		str[j++] = buffer[i++];
	str[j] = '\0';
	return (free(buffer), str);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*str;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = ft_read_file(fd, buffer);
	if (!buffer)
		return (NULL);
	str = ft_extract_line(buffer);
	buffer = ft_next_line(buffer);
	if (buffer && !*buffer)
	{
		free(buffer);
		buffer = NULL;
	}
	return (str);
}
