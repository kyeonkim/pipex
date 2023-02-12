/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyeonkim <kyeonkim@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/30 15:03:53 by kyeonkim          #+#    #+#             */
/*   Updated: 2023/02/12 19:38:00 by kyeonkim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H
# include <stdio.h>
# include <fcntl.h>
# include <unistd.h>
# include <sys/errno.h>
# include <string.h>
# include <stdlib.h>
# include <sys/wait.h>
# include "libft/libft.h"
# include "get_next_line.h"
# define IN 0
# define OUT 1

typedef struct s_info {
	int		argc;
	char	**argv;
	char	**envp;
	char	**cmd;
	char	**path;
	char	*filepath;
	char	*infile;
	int		in_fd;
	int		out_fd;
	int		filedes[2];
	int		prev_pipe_fd;
	int		cmd_cnt;
	int		first_cmd_idx;
	int		cur_idx;
	int		end_idx;
	int		isuse_here_doc;
}	t_info;
char	**ft_add_null_cmd(char **cmd);
void	ft_find_path(t_info *info);
void	ft_find_file(t_info *info, char *file);
char	**ft_get_cmd(char *cmd);
void	ft_execve(char *filepath, char *argv[], char *envp[]);
int		ft_check_full_path(t_info *info, char *full_path);
void	ft_print_err(const char *str, int errnum);
void	ft_init_info(t_info *info, int argc, char *argv[], char *envp[]);
void	ft_here_doc(t_info *info, char *limiter);
#endif
