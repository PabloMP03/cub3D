/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:41:00 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/09/27 12:41:00 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strjoin_gnl_bonus(char const *s1, char const *s2)
{
	size_t	size_s1;
	size_t	size_s2;
	size_t	i;
	char	*res;

	size_s1 = ft_strlen_gnl(s1, '\0');
	size_s2 = ft_strlen_gnl(s2, '\0');
	i = 0;
	res = (char *)malloc(sizeof(char) * (size_s1 + size_s2 + 1));
	if (!res)
		return (NULL);
	while (s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	i = 0;
	while (s2[i])
		res[size_s1++] = s2[i++];
	res[size_s1] = '\0';
	return (res);
}

size_t	ft_strlen_gnl(const char *s, char c)
{
	size_t	i;

	i = 0;
	while (s[i] && s[i] != c)
	{
		i++;
	}
	return (i);
}
