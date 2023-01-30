/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ptostr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/03 19:05:24 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/11/23 22:01:50 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_ptostr(unsigned long long p)
{
	char	addr[P_SIZE];
	int		index;

	index = 0;
	if (!p)
	{
		addr[index] = '0';
		index++;
	}
	while (p)
	{
		addr[index] = "0123456789abcdef"[p % 16];
		p /= 16;
		index++;
	}
	addr[index] = 0;
	ft_strrev(addr);
	return (ft_strjoin("0x", addr));
}
