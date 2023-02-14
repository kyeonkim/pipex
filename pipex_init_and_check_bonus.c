/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_init_and_check_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/02 16:31:53 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/14 15:26:16 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex_bonus.h"

void	ft_here_doc(t_info *info, char *limiter)
{
	char	*str;

	info->cmd_cnt--;
	info->first_cmd_idx++;
	info->cur_idx++;
	info->isuse_here_doc = 1;
	info->in_fd = open("temp_file", O_WRONLY | O_TRUNC | O_CREAT, 0644);
	while (1)
	{
		ft_printf("> ");
		str = get_next_line(STDIN_FILENO);
		if (!str || !ft_strncmp(str, limiter, ft_strlen(str) - 1))
			break ;
		write(info->in_fd, str, ft_strlen(str));
		free(str);
	}
	free(str);
	info->infile = "temp_file";
	close(info->in_fd);
}

int	ft_check_full_path(t_info *info, char *full_path)
{
	if (!access(full_path, F_OK))
	{
		info->filepath = full_path;
		return (1);
	}
	else
		return (0);
}

void	ft_print_err(const char *str, int errnum)
{
	perror(str);
	exit(errnum);
}

void	ft_init_info(t_info *info, int argc, char *argv[], char *envp[])
{
	info->argc = argc;
	info->argv = argv;
	info->envp = envp;
	info->cmd = NULL;
	info->path = NULL;
	info->filepath = NULL;
	info->in_fd = -1;
	info->out_fd = -1;
	info->prev_pipe_fd = -1;
	info->cmd_cnt = argc - 3;
	info->first_cmd_idx = 2;
	info->cur_idx = 2;
	info->end_idx = argc - 2;
	info->isuse_here_doc = 0;
	info->infile = NULL;
}
