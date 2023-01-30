/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/14 16:12:28 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/22 18:52:45 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_strdup(const char *s1)
{
	char	*s2;
	char	*p;

	s2 = (char *) malloc (sizeof(char) * (ft_strlen(s1) + 1));
	if (!s2)
		return (0);
	p = s2;
	while (*s1)
		*p++ = *s1++;
	*p = 0;
	return (s2);
}
