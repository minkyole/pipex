/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:47:42 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/22 22:47:46 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H
# define READ 0
# define WRITE 1
# define STDIN 0
# define STDOUT 1
# define STDERR 2
# include <unistd.h>

typedef struct s_pipex
{
	char	**cmd;
	char	infile;
	char	outfile;
	int		**fildes;
	char	**env;
	char	**argv;
	int		pipe_num;
	char	*path;
	pid_t	pid1;
	pid_t	pid2;
	int		num;
	int		stat_loc;
	int		here_doc;
}	t_pipex;

int		execve_start_first(t_pipex *pipex, char **env);
int		execve_start_last(t_pipex *pipex, char **env);
int		execve_start_cmd(t_pipex *pipex, char **env);
int		main(int argc, char **argv, char **env);
void	init_pipex(t_pipex *pipex, char **env, int flag);
void	error(int flag, t_pipex *pipex);
int		check_path(t_pipex *pipex);
char	*where_command_in_path(t_pipex *pipex);
void	fork_process(t_pipex *pipex, char **env);
void	free_pipex(t_pipex *pipex);
void	close_pipe(t_pipex *pipex, int flag);
void	init_pipe(t_pipex *pipex);
void	fork_start(t_pipex *pipex, char **env);
#endif
