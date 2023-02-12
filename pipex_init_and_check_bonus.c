/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_init_and_check_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/02 16:31:53 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/12 15:08:02 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex_bonus.h"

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
	info->cur_cmd = 2;
	info->end_cmd = argc - 2;
}
