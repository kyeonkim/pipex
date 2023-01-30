/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrev.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/03 19:03:20 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/11/11 15:32:13 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	ft_strrev(char *str)
{
	const int	size = ft_strlen(str);
	int			index;

	index = 0;
	while (index < size / 2)
	{
		ft_swap(&str[index], &str[size - index - 1]);
		index++;
	}
}
