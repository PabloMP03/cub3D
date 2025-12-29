/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printfd.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 11:55:51 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/04/04 11:55:51 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTFD_H
# define FT_PRINTFD_H

# include <unistd.h>
# include <stdarg.h>

int		ft_printfd(int fd, const char *format, ...);
int		ft_printd_args(va_list args, char letter, int fd);
int		ft_printd_char(char c, int fd);
int		ft_printd_str(char *str, int fd);
int		ft_printd_int(int nbr, int fd);
int		ft_printd_unsign(unsigned int i, int fd);
int		ft_printd_ptr(unsigned long ptr, int fd);
int		ft_printd_hex(unsigned int nbr, int lower, int fd);

#endif