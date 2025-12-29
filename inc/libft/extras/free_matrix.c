/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_matrix.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 14:37:35 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/18 18:25:50 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "extras.h"

void	free_matrix(void ***mat)
{
	int	i;
	int	c;

	i = 0;
	if (!mat || !*mat)
		return ;
	while (mat[i])
	{
		c = 0;
		while (mat[i][c])
			free(mat[i][c++]);
		free(mat[i++]);
	}
	free(*mat);
	return ;
}
