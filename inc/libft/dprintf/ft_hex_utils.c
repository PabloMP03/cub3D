/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hex_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 12:03:51 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/04/04 12:03:51 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printfd.h"

static int	ft_ptr_util(unsigned long ptr, int fd)
{
	int		size;
	char	*hex;

	hex = "0123456789abcdef";
	size = 0;
	if (ptr >= 16)
		size += ft_ptr_util(ptr / 16, fd);
	size += ft_printd_char(hex[ptr % 16], fd);
	return (size);
}

int	ft_printd_ptr(unsigned long ptr, int fd)
{
	char	*hex;
	int		size;

	hex = "0123456789abcdef";
	if (!ptr)
		return (ft_printd_str("(nil)", fd));
	write (fd, "0x", 2);
	size = 2;
	if (ptr >= 16)
		size += ft_ptr_util(ptr / 16, fd);
	size += ft_printd_char(hex[ptr % 16], fd);
	return (size);
}

int	ft_printd_hex(unsigned int nbr, int lower, int fd)
{
	char	*hex;
	int		size;

	size = 0;
	if (lower == 1)
		hex = "0123456789abcdef";
	else
		hex = "0123456789ABCDEF";
	if (nbr >= 16)
		size += ft_printd_hex(nbr / 16, lower, fd);
	size += ft_printd_char(hex[nbr % 16], fd);
	return (size);
}
