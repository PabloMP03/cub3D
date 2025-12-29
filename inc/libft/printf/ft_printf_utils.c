/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 19:22:39 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/05 19:22:39 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	write (1, &c, 1);
	return (1);
}

int	ft_putstr(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (ft_putstr("(null)"));
	while (str[i])
	{
		write (1, &str[i], 1);
		i++;
	}
	return (i);
}

int	ft_putnbr(int nbr)
{
	unsigned int	nb;
	int				len;

	len = 0;
	if (nbr < 0)
	{
		nb = -nbr;
		len += ft_putchar('-');
	}
	else
		nb = nbr;
	if (nb >= 10)
	{
		len += ft_putnbr(nb / 10);
	}
	len += ft_putchar((nb % 10) + '0');
	return (len);
}

int	ft_print_unsign(unsigned int i)
{
	int	len;

	len = 0;
	if (i >= 10)
		len += ft_print_unsign(i / 10);
	len += ft_putchar((i % 10) + '0');
	return (len);
}
