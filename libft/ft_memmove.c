/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/11 17:01:31 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/28 14:46:30 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char	*cp_dst;
	unsigned char	*cp_src;

	cp_dst = (unsigned char *)dst;
	cp_src = (unsigned char *)src;
	if (dst == src)
		return (dst);
	if (dst < src)
	{
		while (len--)
			*cp_dst++ = *cp_src++;
	}
	else
	{
		while (len-- > 0)
			cp_dst[len] = cp_src[len];
	}
	return (dst);
}
