/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/27 21:11:05 by kyeonkim          #+#    #+#             */
/*   Updated: 2022/11/23 22:42:34 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

static char	*ft_argtostr(va_list ap, char f_ch, int *total)
{
	char	*str;

	str = NULL;
	if (f_ch == 's')
		str = ft_malloc_str(ap);
	else if (f_ch == 'i' || f_ch == 'd')
		str = ft_itoa(va_arg(ap, int));
	else if (f_ch == 'c')
		ft_putchar_cnt((char)va_arg(ap, int), total);
	else if (f_ch == 'p')
		str = ft_ptostr(va_arg(ap, unsigned long long));
	else if (f_ch == 'u')
		str = ft_utostr(va_arg(ap, unsigned int));
	else if (f_ch == 'x')
		str = ft_xtostr(va_arg(ap, unsigned int), X_LOWER);
	else if (f_ch == 'X')
		str = ft_xtostr(va_arg(ap, unsigned int), X_UPPER);
	else if (f_ch == '%')
		ft_putchar_cnt('%', total);
	return (str);
}

static void	ft_free(char **str)
{
	if (!str || *str == NULL)
		return ;
	free(*str);
	*str = NULL;
}

static int	ft_null_check(char *str)
{
	int		len;

	len = 0;
	if (str)
	{
		write(1, str, ft_strlen(str));
		len = ft_strlen(str);
	}
	return (len);
}

int	ft_printf(const char *fmt, ...)
{
	va_list	ap;
	char	*str;
	int		total;

	total = 0;
	va_start(ap, fmt);
	while (*fmt)
	{
		if (*fmt == '%')
		{
			fmt++;
			str = ft_argtostr(ap, *fmt, &total);
			total += ft_null_check(str);
			ft_free(&str);
		}
		else
		{
			ft_putchar_fd(*fmt, 1);
			total++;
		}
		fmt++;
	}
	va_end(ap);
	return (total);
}
