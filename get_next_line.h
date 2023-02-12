/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/18 15:55:03 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/12 17:19:48 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# include <stdlib.h>
# include <unistd.h>
# define BUFFER_SIZE 42

typedef struct s_gnl_info {
	char			*str;
	ssize_t			size;
}	t_gnl_info;
size_t	ft_gnl_strlen(const char *s);
char	*get_next_line(int fd);
char	*ft_gnl_strchr(const char *s, int c);
char	*ft_gnl_strdup(const char *s1);
char	*ft_gnl_strjoin(char *s1, char *s2);
char	*ft_gnl_substr(char const *s, unsigned int start, size_t len);
#endif
