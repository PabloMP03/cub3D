/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:40:44 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/09/27 12:40:44 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_join_free(char *text, char *buffer)
{
	char	*str;

	str = ft_strjoin_gnl_bonus(text, buffer);
	if (!str)
		return (free(buffer), free(text), NULL);
	free(text);
	return (str);
}

char	*ft_read_file(int fd, char	*text)
{
	char	*buffer;
	int		r;

	if (!text)
		text = ft_calloc(1, 1);
	buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	if (!buffer)
		return (free(text), NULL);
	r = 1;
	while (r > 0)
	{
		r = read(fd, buffer, BUFFER_SIZE * sizeof(char));
		if (r == -1)
			return (free(buffer), free(text), NULL);
		buffer[r] = '\0';
		text = ft_join_free(text, buffer);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (free(buffer), text);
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
		str[i] = buffer [i];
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
	static char	*buffer[OPEN_MAX];
	char		*str;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer[fd] = ft_read_file(fd, buffer[fd]);
	if (!buffer[fd])
		return (NULL);
	str = ft_extract_line(buffer[fd]);
	buffer[fd] = ft_next_line(buffer[fd]);
	return (str);
}
