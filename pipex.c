/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/25 20:03:24 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/01/29 20:46:36 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/errno.h>
#include <string.h>
#include <stdlib.h>
#include "libft/libft.h"
#define IN 0
#define OUT 1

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

/*
 * === 구현 ===
 * 1. 환경변수 >>> 완료
 * 2. 파일 검사 >>> 완료
 * 3. pipe
 * 4. dup2
 * 5. execve >>> 완료
 * 6. fork
 * 7. 부모 wait
 * 8. pid == 0 에서 pipe에 담긴 걸 읽어옴
 * 9. 파일 검사, open(O_CREAT), dup2, execve
 * */
// 첫번째 목표 : <infile grep a1  >>> 01/26 완료.
// 두번째 목표 : pipe 를 이용하여 결과값을 자식 프로세스로 전달 >>> 01/29 완료.
// 세번째 목표 : <infile grep a1 | wc -l >>> 현재
int main(int argc, char *argv[], char *envp[])
{
	int		i;
	char	**path;
	char	**cmd1;

	(void)argc;
	(void)argv;
	// PATH === start
	i = 0;
	while (envp[i])
	{
		if (!ft_strncmp(envp[i], "PATH", 4))
			path = ft_split(ft_strchr(envp[i], '/'), ':');
		i++;
	}
	// === end
	// command1 === start
	cmd1 = ft_split(argv[2], ' ');
	// === end
	// 파일 검사 === start
	i = 0;
	int is_file = 0;
	char	*filename;
	char	*s_cmd;

	while (path[i])
	{
		s_cmd = ft_strjoin("/", cmd1[0]);
		filename = ft_strjoin(path[i], s_cmd);
		if (!access(filename, F_OK))
		{
			is_file = 1;
			break;
		}
		i++;
	}
	// === end
	// pipe === start
	int		filedes[2];
	pid_t	childpid;
	//int		status;
	//char	readbuffer[100];
	//int		nbytes;
	int		infile_fd;
	int		outfile_fd;

	infile_fd = open(argv[1], O_RDONLY);
	outfile_fd = open(argv[argc - 1], O_WRONLY | O_TRUNC | O_CREAT, 0644);
	dup2(infile_fd, STDIN_FILENO);
	close(infile_fd);
	pipe(filedes); // 읽기[0], 쓰기[1]
	childpid = fork();
	if (childpid == 0)
	{
		dup2(filedes[OUT], STDOUT_FILENO);
		close(filedes[OUT]);
		close(filedes[IN]);
		// execve === start
		if (!is_file)
			return (0);
		char	**cmd;
		cmd = ft_add_null_cmd(cmd1);
		if(execve(filename, cmd, NULL) == -1)
		{
			printf("프로그램 실행 error: %s\n", strerror(errno));
			return (1);
		}
		// === end
	}
	else
	{
		wait(0);
		dup2(filedes[IN], STDIN_FILENO);
		dup2(outfile_fd, STDOUT_FILENO);
		close(filedes[IN]);
		close(filedes[OUT]);
		close(outfile_fd);
		char **cmd2 = ft_split(argv[3], ' ');
		i = 0;
		is_file = 0;
		while (path[i])
		{
			s_cmd = ft_strjoin("/", cmd2[0]);
			filename = ft_strjoin(path[i], s_cmd);
			if (!access(filename, F_OK))
			{
				is_file = 1;
				break;
			}
			i++;
		}
		if (!is_file)
			return (0);
		char **cmd = ft_add_null_cmd(cmd2);
		if(execve(filename, cmd, NULL) == -1)
		{
			printf("프로그램 실행 error: %s\n", strerror(errno));
			return (1);
		}
	}
	// === end
	return (0);
}
