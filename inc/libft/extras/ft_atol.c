/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 13:24:02 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/02/22 13:24:02 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "extras.h"

long	ft_atol(const char *ptr)
{
	int		i;
	int		sing;
	long	nbr;

	i = 0;
	sing = 1;
	nbr = 0;
	while (ptr[i] == ' ' || (ptr[i] >= 9 && ptr[i] <= 13))
		i++;
	if (ptr[i] == '-' || ptr[i] == '+')
	{
		if (ptr[i] == '-')
			sing = -1;
		i++;
	}
	while (ft_isdigit(ptr[i]))
	{
		nbr = (nbr * 10) + (ptr[i] - '0');
		i++;
	}
	return (nbr * sing);
}
