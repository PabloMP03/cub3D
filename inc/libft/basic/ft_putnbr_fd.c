/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 17:07:01 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/17 14:22:49 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	ft_putchar_fd(char c, int fd);

void	ft_putnbr_fd(int n, int fd)
{
	unsigned int	count;

	if (n < 0)
	{
		count = -n;
		ft_putchar_fd('-', fd);
	}
	else
		count = n;
	if (count >= 10)
		ft_putnbr_fd(count / 10, fd);
	ft_putchar_fd((count % 10) + '0', fd);
}
