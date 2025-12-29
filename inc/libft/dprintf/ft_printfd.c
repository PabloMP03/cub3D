/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printfd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 11:53:42 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/04/04 11:53:42 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printfd.h"

int	ft_printfd(int fd, const char *format, ...)
{
	va_list	args;
	int		size;
	int		i;

	va_start(args, format);
	size = 0;
	i = 0;
	if (!format || fd < 0)
		return (-1);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			size += ft_printd_args(args, format[i + 1], fd);
			i++;
		}
		else
			size += ft_printd_char(format[i], fd);
		i++;
	}
	va_end(args);
	return (size);
}

int	ft_printd_args(va_list args, char letter, int fd)
{
	if (letter == 'c')
		return (ft_printd_char(va_arg(args, int), fd));
	if (letter == 's')
		return (ft_printd_str(va_arg(args, char *), fd));
	if (letter == 'p')
		return (ft_printd_ptr(va_arg(args, unsigned long), fd));
	if (letter == 'd' || letter == 'i')
		return (ft_printd_int(va_arg(args, int), fd));
	if (letter == 'u')
		return (ft_printd_unsign(va_arg(args, unsigned int), fd));
	if (letter == 'x')
		return (ft_printd_hex(va_arg(args, unsigned int), 1, fd));
	if (letter == 'X')
		return (ft_printd_hex(va_arg(args, unsigned int), 0, fd));
	if (letter == '%')
		return (ft_printd_char('%', fd));
	return (0);
}
