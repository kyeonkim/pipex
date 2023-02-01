/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/30 15:03:53 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/01/30 17:51:42 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef PIPEX_H
# define PIPEX_H
# include <stdio.h>
# include <fcntl.h>
# include <unistd.h>
# include <sys/errno.h>
# include <string.h>
# include <stdlib.h>
# include <sys/wait.h>
# include "libft/libft.h"
# define IN 0
# define OUT 1

char	**ft_add_null_cmd(char **cmd);
char	**ft_find_path(char *envp[]);
char	*ft_find_file(char **path, char *file);
char	**ft_get_cmd(char *cmd);
int	ft_execve(char *filepath, char *argv[], char *envp[]);
#endif
