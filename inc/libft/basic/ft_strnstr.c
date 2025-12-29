/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 15:34:55 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/18 14:21:05 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t		i;
	size_t		c;

	i = 0;
	if (!big && !len)
		return (NULL);
	if (!little[0] || little == big)
		return ((char *)big);
	while (big[i] && i < len)
	{
		c = 0;
		while (big[i + c] && little[c] == big[i + c] && (i + c) < len)
		{
			if (!little[c + 1])
				return ((char *)(big + i));
			++c;
		}
		i++;
	}
	return (NULL);
}
