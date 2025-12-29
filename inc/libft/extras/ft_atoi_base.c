/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_base.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 15:28:21 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/02/20 15:28:21 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "extras.h"

static int	get_digit(char c, int base);

int	ft_atoi_base(const char *str, int base)
{
	int	i;
	int	sign;
	int	nbr;
	int	digit;

	i = 0;
	sign = 1;
	nbr = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		digit = get_digit(str[i], base);
		if (digit == -1)
			break ;
		nbr = (nbr * base) + digit;
		i++;
	}
	return (nbr * sign);
}

static int	get_digit(char c, int base)
{
	int	i;

	if (c >= '0' && c <= '9')
		i = c - '0';
	else if (c >= 'A' && c <= 'F')
		i = c - 'A' + 10;
	else if (c >= 'a' && c <= 'f')
		i = c - 'a' + 10;
	else
		return (-1);
	if (i >= base)
		return (-1);
	return (i);
}
