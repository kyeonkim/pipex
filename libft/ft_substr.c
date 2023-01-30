/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/14 16:48:02 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/28 14:15:44 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char			*sub_s;
	char			*p;
	unsigned int	slen;

	slen = ft_strlen(s);
	if (slen < start)
		len = 0;
	else if (len > slen - start)
		len = slen - start;
	sub_s = (char *) malloc (sizeof(char) * (len + 1));
	if (!sub_s)
		return (0);
	while (*s && start--)
		s++;
	p = sub_s;
	while (*s && len--)
		*p++ = *s++;
	*p = 0;
	return (sub_s);
}
