/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 22:38:27 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/01 11:36:16 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

int			ft_printf(const char *format, ...);
int			converter(va_list args, char letter);
int			ft_putchar(char c);
int			ft_putstr(char *str);
int			ft_putnbr(int nbr);
int			ft_print_unsign(unsigned int i);
int			ft_print_ptr(unsigned long ptr);
int			ft_print_hex(unsigned int nbr, int lower);

#endif
