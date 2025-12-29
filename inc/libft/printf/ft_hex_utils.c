/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hex_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 21:52:09 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/05 21:52:09 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_ptr_util(unsigned long ptr)
{
	int		len;
	char	*hex;

	hex = "0123456789abcdef";
	len = 0;
	if (ptr >= 16)
		len += ft_ptr_util(ptr / 16);
	len += ft_putchar(hex[ptr % 16]);
	return (len);
}

int	ft_print_ptr(unsigned long ptr)
{
	char	*hex;
	int		len;

	hex = "0123456789abcdef";
	if (!ptr)
		return (ft_putstr("(nil)"));
	write (1, "0x", 2);
	len = 2;
	if (ptr >= 16)
		len += ft_ptr_util(ptr / 16);
	len += ft_putchar(hex[ptr % 16]);
	return (len);
}

int	ft_print_hex(unsigned int nbr, int lower)
{
	char	*hex;
	int		len;

	len = 0;
	if (lower == 1)
		hex = "0123456789abcdef";
	else
		hex = "0123456789ABCDEF";
	if (nbr >= 16)
		len += ft_print_hex(nbr / 16, lower);
	len += ft_putchar(hex[nbr % 16]);
	return (len);
}
