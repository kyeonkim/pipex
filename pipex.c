/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/25 20:03:24 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/02 16:37:05 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

static int	ft_check_full_path(t_info *info, char *full_path)
{
	if (!access(full_path, F_OK))
	{
		info->filepath = full_path;
		return (1);
	}
	else
		return (0);
}

static void	ft_child(t_info *info)
{
	char	**cmd;

	dup2(info->filedes[OUT], STDOUT_FILENO);
	close(info->filedes[IN]);
	close(info->filedes[OUT]);
	cmd = ft_get_cmd(info->argv[2]);
	if (!ft_check_full_path(info, cmd[0]))
		ft_find_file(info, cmd[0]);
	ft_execve(info->filepath, cmd, info->envp);
}

static void	ft_parent(t_info *info)
{
	char	**cmd;

	dup2(info->filedes[IN], STDIN_FILENO);
	dup2(info->out_fd, STDOUT_FILENO);
	close(info->filedes[IN]);
	close(info->filedes[OUT]);
	close(info->out_fd);
	cmd = ft_get_cmd(info->argv[3]);
	if (!ft_check_full_path(info, cmd[0]))
		ft_find_file(info, cmd[0]);
	ft_execve(info->filepath, cmd, info->envp);
}

static void	pipex(t_info *info)
{
	pid_t	childpid;

	dup2(info->in_fd, STDIN_FILENO);
	close(info->in_fd);
	pipe(info->filedes);
	childpid = fork();
	if (childpid == 0)
		ft_child(info);
	else
	{
		waitpid(childpid, 0, WNOHANG);
		ft_parent(info);
	}
}

int	main(int argc, char *argv[], char *envp[])
{
	t_info info;

	if (argc != 5)
		ft_print_err("Please check the arguments.", EXIT_FAILURE);
	ft_init_info(&info, argc, argv, envp);
	info.in_fd = open(argv[1], O_RDONLY);
	if  (info.in_fd == -1)
		ft_print_err(NULL, errno);
	info.out_fd = open(argv[argc - 1], O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (info.out_fd == -1)
		ft_print_err(NULL, errno);
	ft_find_path(&info);
	pipex(&info);
	exit(EXIT_SUCCESS);
}
