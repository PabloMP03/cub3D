/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 17:09:34 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/17 12:08:34 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	*ft_calloc(size_t c, size_t n)
{
	void	*ptr;
	size_t	res;
	size_t	i;
	char	*ptr_c;

	if ((c == 0) || (n == 0))
	{
		c = 1;
		n = 0;
	}
	res = (c * n);
	ptr = malloc(res);
	if (!ptr)
		return (NULL);
	ptr_c = (char *)ptr;
	i = 0;
	while (i < res)
	{
		ptr_c[i] = '\0';
		i++;
	}
	ptr = (void *)ptr_c;
	return (ptr);
}
