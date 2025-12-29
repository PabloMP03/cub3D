/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 17:06:06 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/17 14:19:24 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t	i;
	char	val;
	char	*buff;

	i = 0;
	val = (char)c;
	buff = (char *)s;
	while (i < n)
	{
		if (buff[i] == val)
			return ((void *)&buff[i]);
		else
			i++;
	}
	return (NULL);
}
