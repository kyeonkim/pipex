/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/30 15:39:27 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/01/30 18:21:07 by kyeonkim         ###   ########.fr       */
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
		if (!ft_strncmp(envp[i], "PATH=", 5))
			path = ft_split(ft_strchr(envp[i], '/'), ':');
		i++;
	}
	return (path);
}

char	*ft_find_file(char **path, char *file)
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

char	**ft_get_cmd(char *cmd)
{
	char	**s_cmd;

	s_cmd = ft_add_null_cmd(ft_split(cmd, ' '));
	return (s_cmd);
}

int	ft_execve(char *filepath, char *argv[], char *envp[])
{
	if (execve(filepath, argv, envp) == -1)
	{
		if (errno == 14)
		{
			write(2, argv[0], ft_strlen(argv[0]));
			write(2, " : command not found", 20);
			write(2, "\n", 1);
		}
		else
			perror(NULL);
		exit(errno);
	}
	exit(EXIT_FAILURE);
}
