/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 15:52:39 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/17 15:17:54 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int		i;
	char	c_new;

	i = 0;
	c_new = (char)c;
	while (s[i])
		i++;
	while (i >= 0)
	{
		if (s[i] != c_new)
			i--;
		else
			return ((char *)&s[i]);
	}
	return (NULL);
}
