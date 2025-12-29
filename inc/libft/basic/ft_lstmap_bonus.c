/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:03:45 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/17 13:57:43 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

static t_list	*ft_lstcreate(t_list *list, void *(*f)(void *),
					void (*del)(void *));

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_node;
	t_list	*top_node;

	new_node = ft_lstcreate(lst, f, del);
	if (!new_node)
		return (NULL);
	top_node = new_node;
	lst = lst->next;
	while (lst)
	{
		new_node->next = ft_lstnew(f(lst->content));
		if (!new_node->next)
		{
			ft_lstclear(&top_node, del);
			return (NULL);
		}
		new_node = new_node->next;
		lst = lst->next;
	}
	new_node->next = NULL;
	return (top_node);
}

static t_list	*ft_lstcreate(t_list *list, void *(*f)(void *),
void (*del)(void *))
{
	t_list	*new_node;
	void	*content;

	if (!list || !f || !del)
		return (NULL);
	content = f(list->content);
	new_node = ft_lstnew(content);
	if (!new_node)
	{
		del(content);
		return (NULL);
	}
	return (new_node);
}
