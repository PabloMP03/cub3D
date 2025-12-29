/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 11:58:47 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/17 12:05:54 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	ft_bzero(void *buff, size_t n)
{
	size_t	i;
	char	*char_buffer;

	i = 0;
	char_buffer = (char *)buff;
	while (i < n)
	{
		char_buffer[i] = '\0';
		i++;
	}
}
