/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/13 20:00:33 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/28 13:33:28 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	char	*hs;
	char	*nd;
	int		i;

	if (*needle == 0)
		return ((char *)haystack);
	hs = (char *)haystack;
	nd = (char *)needle;
	while (*hs && len)
	{
		i = 0;
		while (hs[i] && hs[i] == nd[i] && len)
		{
			i++;
			len--;
		}
		if (!nd[i])
			return (hs);
		else
			len += i;
		hs++;
		len--;
	}
	return (0);
}
