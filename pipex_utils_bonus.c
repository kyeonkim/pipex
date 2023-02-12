/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/30 15:39:27 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/09 19:15:36 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex_bonus.h"

char	**ft_add_null_cmd(char **cmd)
{
	char	**new_cmd;
	int		len;

	len = 0;
	while (cmd[len])
		len++;
	new_cmd = (char **)malloc(sizeof(char *) * (len + 1));
	len = 0;
	while (cmd[len])
	{
		new_cmd[len] = cmd[len];
		len++;
	}
	new_cmd[len] = NULL;
	return (new_cmd);
}

void	ft_find_path(t_info *info)
{
	int		i;

	i = 0;
	while (info->envp[i])
	{
		if (!ft_strncmp(info->envp[i], "PATH=", 5))
			info->path = ft_split(ft_strchr(info->envp[i], '/'), ':');
		i++;
	}
}

void	ft_find_file(t_info *info, char *file)
{
	int		is_find_file;
	int		i;

	i = 0;
	is_find_file = 0;
	while (info->path[i])
	{
		info->filepath = ft_strjoin(info->path[i], ft_strjoin("/", file));
		if (!access(info->filepath, F_OK))
		{
			is_find_file = 1;
			break ;
		}
		i++;
	}
	if (!is_find_file)
	{
		write(2, file, ft_strlen(file));
		write(2, " : command not found", 20);
		write(2, "\n", 1);
		exit(127);
	}
}

char	**ft_get_cmd(char *cmd)
{
	char	**s_cmd;

	s_cmd = ft_add_null_cmd(ft_split(cmd, ' '));
	return (s_cmd);
}

void	ft_execve(char *filepath, char **cmd, char *envp[])
{
	if (execve(filepath, cmd, envp) == -1)
	{
		perror(NULL);
		exit(errno);
	}
}
