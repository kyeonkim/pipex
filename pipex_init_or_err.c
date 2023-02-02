/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_init_or_err.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/02 16:31:53 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/02 16:35:48 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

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
}

