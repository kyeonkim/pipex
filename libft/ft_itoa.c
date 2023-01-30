/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/07/15 15:17:01 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/11/11 15:53:42 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

static int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	else
		return (n);
}

char	*ft_itoa(int n)
{
	char	arr[12];
	int		index;
	int		sign;

	index = 0;
	sign = 1;
	if (!n)
		arr[index++] = '0';
	if (n < 0)
		sign = -sign;
	while (n)
	{
		arr[index] = ft_abs(n % 10) + '0';
		index++;
		n /= 10;
	}
	arr[index] = 0;
	ft_strrev(arr);
	if (sign < 0)
		return (ft_strjoin("-", arr));
	else
		return (ft_strdup(arr));
}
