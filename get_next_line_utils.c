/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/18 15:52:28 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/12 17:18:46 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

size_t	ft_gnl_strlen(const char *s)
{
	char	*p;
	int		len;

	p = (char *)s;
	len = 0;
	while (*p)
	{
		p++;
		len++;
	}
	return (len);
}

char	*ft_gnl_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (0);
}

char	*ft_gnl_strdup(const char *s1)
{
	char	*s2;
	char	*p;

	s2 = (char *) malloc (sizeof(char) * (ft_gnl_strlen(s1) + 1));
	if (!s2)
		return (0);
	p = s2;
	while (*s1)
		*p++ = *s1++;
	*p = 0;
	return (s2);
}

char	*ft_gnl_strjoin(char *s1, char *s2)
{
	char	*str;
	char	*p;
	char	*free_p;

	if (!s1)
		return (ft_gnl_strdup(s2));
	str = (char *) malloc (sizeof(char) * \
			(ft_gnl_strlen(s1) + ft_gnl_strlen(s2) + 1));
	if (!str)
		return (0);
	p = str;
	free_p = s1;
	while (*s1)
		*p++ = *s1++;
	while (*s2)
		*p++ = *s2++;
	*p = 0;
	free(free_p);
	return (str);
}

char	*ft_gnl_substr(char const *s, unsigned int start, size_t len)
{
	char			*sub_s;
	char			*p;
	unsigned int	slen;

	slen = ft_gnl_strlen(s);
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
