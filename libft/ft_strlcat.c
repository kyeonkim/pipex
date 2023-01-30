/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/13 16:25:49 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/22 18:54:51 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	unsigned int	size;

	size = 0;
	while (dst[size] && size < dstsize)
		size++;
	if (size < dstsize)
	{
		while (*src && size + 1 < dstsize)
		{
			dst[size] = *src++;
			size++;
		}
		dst[size] = 0;
	}
	size += ft_strlen(src);
	return (size);
}
