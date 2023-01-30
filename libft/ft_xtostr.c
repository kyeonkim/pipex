/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_xtostr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/03 19:04:07 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/11/23 22:02:30 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_xtostr(unsigned long x, int isupper)
{
	char	hex[X_SIZE];
	int		index;

	index = 0;
	if (!x)
	{
		hex[index] = '0';
		index++;
	}
	while (x)
	{
		if (isupper)
			hex[index] = "0123456789ABCDEF"[x % 16];
		else
			hex[index] = "0123456789abcdef"[x % 16];
		x /= 16;
		index++;
	}
	hex[index] = 0;
	ft_strrev(hex);
	return (ft_strdup(hex));
}
