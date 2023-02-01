/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/25 20:03:24 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/01/30 18:12:15 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

static int	ft_child(int filedes[], char *command, char *envp[])
{
	char	**cmd;

	dup2(filedes[OUT], STDOUT_FILENO);
	close(filedes[IN]);
	close(filedes[OUT]);
	cmd = ft_get_cmd(command);
	return (ft_execve(ft_find_file(ft_find_path(envp), cmd[0]), cmd, envp));
}

static int	ft_parent(int filedes[], char *command, char *envp[], int out_fd)
{
	char	**cmd;

	dup2(filedes[IN], STDIN_FILENO);
	dup2(out_fd, STDOUT_FILENO);
	close(filedes[IN]);
	close(filedes[OUT]);
	close(out_fd);
	cmd = ft_get_cmd(command);
	return (ft_execve(ft_find_file(ft_find_path(envp), cmd[0]), cmd, envp));
}

static int	pipex(char *argv[], char *envp[], int in_fd, int out_fd)
{
	int		filedes[2];
	pid_t	childpid;

	dup2(in_fd, STDIN_FILENO);
	close(in_fd);
	pipe(filedes);
	childpid = fork();
	if (childpid == 0)
		return (ft_child(filedes, argv[2], envp));
	else
	{
		wait(0);
		return (ft_parent(filedes, argv[3], envp, out_fd));
	}
}

static int	ft_print_err(const char *str, int errnum)
{
	perror(str);
	exit(errnum);
}

int	main(int argc, char *argv[], char *envp[])
{
	int		infile_fd;
	int		outfile_fd;
	int		state;

	if (argc != 5)
		ft_print_err("Please check the arguments.", EXIT_FAILURE);
	if (!argv[1])
		ft_print_err(strerror(22), 22); 
	infile_fd = open(argv[1], O_RDONLY);
	if (infile_fd == -1)
		ft_print_err(NULL, errno);
	outfile_fd = open(argv[argc - 1], O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (outfile_fd == -1)
		ft_print_err(NULL, errno);
	state = pipex(argv, envp, infile_fd, outfile_fd);
	if (state)
		exit(state);
	exit(EXIT_SUCCESS);
}
