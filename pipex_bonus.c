/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/25 20:03:24 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/15 15:00:19 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex_bonus.h"

static void	ft_end_cmd(t_info *info)
{
	const char	*outfile = info->argv[info->argc - 1];
	char		**cmd;

	if (info->isuse_here_doc)
		info->out_fd = open(outfile, O_WRONLY | O_APPEND | O_CREAT, 0644);
	else
		info->out_fd = open(outfile, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (info->out_fd == -1)
		ft_print_err(NULL, errno);
	dup2(info->prev_pipe_fd, STDIN_FILENO);
	dup2(info->out_fd, STDOUT_FILENO);
	close(info->prev_pipe_fd);
	close(info->out_fd);
	cmd = ft_get_cmd(info->argv[info->end_idx]);
	if (!ft_check_full_path(info, cmd[0]))
		ft_find_file(info, cmd[0]);
	ft_execve(info->filepath, cmd, info->envp);
}

static void	ft_cmd(t_info *info)
{
	char	**cmd;

	if (info->cur_idx == info->first_cmd_idx)
	{
		info->in_fd = open(info->infile, O_RDONLY);
		if (info->in_fd == -1)
			ft_print_err(info->infile, errno);
		dup2(info->in_fd, STDIN_FILENO);
		dup2(info->filedes[OUT], STDOUT_FILENO);
		close(info->in_fd);
	}
	else
	{
		dup2(info->prev_pipe_fd, STDIN_FILENO);
		dup2(info->filedes[OUT], STDOUT_FILENO);
		close(info->prev_pipe_fd);
	}
	close(info->filedes[IN]);
	close(info->filedes[OUT]);
	cmd = ft_get_cmd(info->argv[info->cur_idx]);
	if (!ft_check_full_path(info, cmd[0]))
		ft_find_file(info, cmd[0]);
	ft_execve(info->filepath, cmd, info->envp);
}

static void	ft_child_wait(t_info *info, int cmd_cnt)
{
	while (cmd_cnt--)
		wait(NULL);
	if (info->isuse_here_doc)
	{
		if (unlink(info->infile) == -1)
			ft_print_err(NULL, errno);
	}
}

static void	pipex(t_info *info, int cmd_cnt)
{
	pid_t	childpid;

	while (cmd_cnt)
	{
		if (1 != cmd_cnt--)
			pipe(info->filedes);
		childpid = fork();
		if (childpid == 0 && info->cur_idx == info->end_idx)
			ft_end_cmd(info);
		else if (childpid == 0)
			ft_cmd(info);
		else
		{
			close(info->filedes[1]);
			if (info->prev_pipe_fd != -1)
				close(info->prev_pipe_fd);
			info->prev_pipe_fd = info->filedes[0];
		}
		info->cur_idx++;
	}
}

int	main(int argc, char *argv[], char *envp[])
{
	t_info	info;

	if (argc < 5)
		ft_print_err("Please check the arguments.", EXIT_FAILURE);
	ft_init_info(&info, argc, argv, envp);
	ft_find_path(&info);
	if (!ft_strncmp(info.argv[1], "here_doc", 8))
		ft_here_doc(&info, ft_strjoin(info.argv[2], "\n"));
	else
		info.infile = info.argv[1];
	pipex(&info, info.cmd_cnt);
	ft_child_wait(&info, info.cmd_cnt);
	exit(EXIT_SUCCESS);
}
