/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 21:52:19 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/05 21:52:19 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;
	int		i;

	va_start(args, format);
	len = 0;
	i = 0;
	if (!format)
		return (-1);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			len += converter(args, format[i + 1]);
			i++;
		}
		else
			len += ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (len);
}

int	converter(va_list args, char letter)
{
	if (letter == 'c')
		return (ft_putchar(va_arg(args, int)));
	if (letter == 's')
		return (ft_putstr(va_arg(args, char *)));
	if (letter == 'p')
		return (ft_print_ptr(va_arg(args, unsigned long)));
	if (letter == 'd' || letter == 'i')
		return (ft_putnbr(va_arg(args, int)));
	if (letter == 'u')
		return (ft_print_unsign(va_arg(args, unsigned int)));
	if (letter == 'x')
		return (ft_print_hex(va_arg(args, unsigned int), 1));
	if (letter == 'X')
		return (ft_print_hex(va_arg(args, unsigned int), 0));
	if (letter == '%')
		return (ft_putchar('%'));
	return (0);
}
