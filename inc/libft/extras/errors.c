/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 17:54:33 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/18 18:27:19 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "extras.h"

void	errors(char *str, char *res, int err)
{
	if (res == NULL)
	{
		ft_putstr_fd(str, 2);
		ft_putstr_fd("\n", 2);
		if (err == 1)
			exit(EXIT_FAILURE);
	}
	else
	{
		ft_putstr_fd(str, 2);
		ft_putstr_fd(res, 2);
		ft_putstr_fd("\n", 2);
		if (err == 1)
			exit(EXIT_FAILURE);
	}
}
