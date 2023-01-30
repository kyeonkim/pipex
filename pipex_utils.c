/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/30 15:39:27 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/01/30 16:03:50 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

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

char	**ft_find_path(char *envp[])
{
	char	**path;
	int		i;

	i = 0;
	path = NULL;
	while (envp[i])
	{
		if (!ft_strncmp(envp[i], "PATH", 4))
			path = ft_split(ft_strchr(envp[i], '/'), ':');
		i++;
	}
	return (path);
}

char	*ft_find_access_file(char **path, char *file)
{
	char	*filepath;
	int		i;

	i = 0;
	while (path[i])
	{
		filepath = ft_strjoin(path[i], ft_strjoin("/", file));
		if (!access(filepath, F_OK))
			return (filepath);
		i++;
	}
	return (NULL);
}

void	ft_execute_child(int filedes[], char **path, char *command)
{
	char	**cmd;

	dup2(filedes[OUT], STDOUT_FILENO);
	close(filedes[IN]);
	close(filedes[OUT]);
	cmd = ft_split(command, ' ');
	cmd = ft_add_null_cmd(cmd);
	if (execve(ft_find_access_file(path, cmd[0]), cmd, NULL) == -1)
	{
		ft_printf("execve error: %s\n", strerror(errno));
		exit(1);
	}
}

void	ft_execute_parent(int filedes[], char **path, char *command, int fd)
{
	char	**cmd;

	dup2(filedes[IN], STDIN_FILENO);
	dup2(fd, STDOUT_FILENO);
	close(filedes[IN]);
	close(filedes[OUT]);
	close(fd);
	cmd = ft_split(command, ' ');
	cmd = ft_add_null_cmd(cmd);
	if (execve(ft_find_access_file(path, cmd[0]), cmd, NULL) == -1)
	{
		ft_printf("execve error: %s\n", strerror(errno));
		exit(1);
	}
}
