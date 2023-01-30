/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utostr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/03 19:04:46 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/11/23 22:02:21 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_utostr(unsigned long u)
{
	char	ul[U_SIZE];
	int		index;

	index = 0;
	if (!u)
	{
		ul[index] = '0';
		index++;
	}
	while (u)
	{
		ul[index] = "0123456789"[u % 10];
		u /= 10;
		index++;
	}
	ul[index] = 0;
	ft_strrev(ul);
	return (ft_strdup(ul));
}
