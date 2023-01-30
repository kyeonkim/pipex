/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/25 20:03:24 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/01/30 15:52:14 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

int	main(int argc, char *argv[], char *envp[])
{
	char	**path;
	int		filedes[2];
	pid_t	childpid;
	int		infile_fd;
	int		outfile_fd;

	path = ft_find_path(envp);
	if (!path)
		exit(1);
	infile_fd = open(argv[1], O_RDONLY);
	outfile_fd = open(argv[argc - 1], O_WRONLY | O_TRUNC | O_CREAT, 0644);
	dup2(infile_fd, STDIN_FILENO);
	close(infile_fd);
	pipe(filedes);
	childpid = fork();
	if (childpid == 0)
		ft_execute_child(filedes, path, argv[2]);
	else
	{
		wait(0);
		ft_execute_parent(filedes, path, argv[3], outfile_fd);
	}
	exit(0);
}
