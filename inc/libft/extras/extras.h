/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extras.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:39:59 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/01 11:29:50 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXTRAS_H
# define EXTRAS_H

# include "../libft.h"

void	close_pipe(int *fd);
void	errors(char *str, char *res, int err);
void	free_arrays(void **arr);
void	free_matrix(void ***matrix);
int		ft_atoi_base(const char *str, int base);
long	ft_atol(const char *nptr);
int		ft_is_space(char c);
int		ft_is_directory(const char *path);
int		ft_str_isalnum(char *c);
int		ft_max(int x, int y);

#endif
