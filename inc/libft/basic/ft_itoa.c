/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 17:28:16 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/01 11:32:36 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

static size_t	count_digits(int n);
static size_t	is_negative(int n);
static char		*rev_string(char *str);
static int		convert_neg(int n);

char	*ft_itoa(int n)
{
	char	*res;
	size_t	len;
	size_t	i;
	int		neg;

	if (n == -2147483648)
		return (ft_strdup("-2147483648"));
	neg = is_negative(n);
	len = count_digits(n) + neg + 1;
	res = (char *)malloc(sizeof(char) * len);
	if (!res)
		return (NULL);
	i = 0;
	n = convert_neg(n);
	while (n > 0)
	{
		res[i++] = (n % 10) + '0';
		n = n / 10;
	}
	if (neg == 1)
		res[i++] = '-';
	if (i == 0)
		res[i++] = '0';
	res[i] = '\0';
	return (rev_string(res));
}

static char	*rev_string(char *str)
{
	char	tmp;
	int		i;
	int		j;
	int		k;

	i = 0;
	k = ft_strlen(str);
	j = k - 1;
	while (i < j)
	{
		tmp = str[i];
		str[i] = str[j];
		str[j] = tmp;
		j--;
		i++;
	}
	return (str);
}

static size_t	count_digits(int n)
{
	int	c;

	c = 0;
	if (n == 0)
		c = 1;
	if (n < 0)
	{
		n *= -1;
	}
	while (n != 0)
	{
		n = n / 10;
		c++;
	}
	return (c);
}

static size_t	is_negative(int n)
{
	if (n < 0)
		return (1);
	else
		return (0);
}

static int	convert_neg(int n)
{
	if (n < 0)
		return (n * -1);
	return (n);
}
