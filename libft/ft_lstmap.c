/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/22 15:03:05 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/28 16:28:47 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_lst;
	t_list	*f_temp;
	t_list	*head;
	void	*ptr;

	if (!lst || !f)
		return (0);
	new_lst = 0;
	head = lst;
	while (head)
	{
		ptr = f(head -> content);
		f_temp = ft_lstnew(ptr);
		if (!f_temp)
		{
			ft_lstclear(&new_lst, del);
			del(ptr);
			return (new_lst);
		}
		ft_lstadd_back(&new_lst, f_temp);
		head = head -> next;
	}
	return (new_lst);
}
