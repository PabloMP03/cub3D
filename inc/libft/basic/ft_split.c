/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 17:29:24 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/01 11:34:36 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

static void		*ft_free_mem(char **str, size_t s2);
static char		**ft_createsubs(char **str, char const *s, char c,
					size_t n_words);
static size_t	ft_count_words(char const *str, char c);
static size_t	ft_strsublen(char const *s, char c);

char	**ft_split(char const *s, char c)
{
	size_t	len;
	char	**str;

	if (!s)
		return (NULL);
	len = ft_count_words(s, c);
	str = (char **)malloc(sizeof(char *) * (len + 1));
	if (!str)
		return (NULL);
	if (len > 0)
		str = ft_createsubs(str, s, c, len);
	str[len] = NULL;
	return (str);
}

static void	*ft_free_mem(char **str, size_t s2)
{
	size_t	i;

	i = 0;
	while (i < s2)
	{
		free (str[i]);
		i++;
	}
	return ((void *)str);
}

static char	**ft_createsubs(char **str, char const *s, char c, size_t n_len)
{
	size_t	i;
	size_t	j;
	size_t	s2;
	size_t	len;

	i = 0;
	s2 = 0;
	while (s2 < n_len)
	{
		while (s[i] == c)
			i++;
		len = ft_strsublen(&s[i], c);
		str[s2] = (char *)malloc(sizeof(char) * (len + 1));
		if (!str[s2])
			return ((char **)ft_free_mem(str, s2));
		j = 0;
		while (s[i] && s[i] != c)
			str[s2][j++] = s[i++];
		str[s2][j] = '\0';
		s2++;
	}
	return (str);
}

static size_t	ft_count_words(char const *str, char c)
{
	size_t	s2;
	size_t	i;
	int		if_word;

	if_word = 0;
	if (!str)
		return (0);
	s2 = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] != c && !if_word)
		{
			if_word = 1;
			s2++;
		}
		else if (str[i] == c)
			if_word = 0;
		i++;
	}
	return (s2);
}

static size_t	ft_strsublen(char const *s, char c)
{
	size_t	i;
	size_t	j;

	j = 0;
	while (s[j] == c)
		j++;
	i = 0;
	while (s[j] && s[j] != c)
	{
		j++;
		i++;
	}
	return (i);
}
