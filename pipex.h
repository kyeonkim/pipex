/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/30 15:03:53 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/01/30 15:43:25 by kyeonkim         ###   ########.fr       */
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
# include "libft/libft.h"
# define IN 0
# define OUT 1

char	**ft_add_null_cmd(char **cmd);
char	**ft_find_path(char *envp[]);
char	*ft_find_access_file(char **path, char *file);
void	ft_execute_child(int filedes[], char **path, char *command);
void	ft_execute_parent(int filedes[], char **path, char *command, int fd);
#endif
