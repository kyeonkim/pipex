/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/14 17:35:00 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/07/22 18:59:35 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

static int		ft_isset(char c, char const *set);

char	*ft_strtrim(char const *s1, char const *set)
{
	int		start;
	int		end;

	if (!set || !s1)
		return (0);
	start = 0;
	end = 0;
	end = ft_strlen(s1);
	while (ft_isset(s1[start], set))
		start++;
	while (ft_isset(s1[end - 1], set))
		end--;
	return (ft_substr(s1, start, end - start));
}

static int	ft_isset(char c, char const *set)
{
	while (*set)
	{
		if (c == *set)
			return (1);
		set++;
	}
	return (0);
}
