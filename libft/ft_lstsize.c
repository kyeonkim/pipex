/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/18 17:38:09 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/22 18:13:51 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	t_list	*head;
	int		lst_size;

	if (!lst)
		return (0);
	head = lst;
	lst_size = 0;
	while (head)
	{
		lst_size++;
		head = head -> next;
	}
	return (lst_size);
}
