/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:48:02 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/22 22:48:05 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <unistd.h>
# define READ 0
# define WRITE 1
# define STDIN 0
# define STDOUT 1
# define STDERR 2

typedef struct s_pipex
{
	char	**cmd1;
	char	**cmd2;
	char	infile;
	char	outfile;
	int		fildes[2];
	char	**env;
	char	**argv;
	char	*path;
	pid_t	pid1;
	pid_t	pid2;
}	t_pipex;

int		execve_start_cmd1(t_pipex *pipex, char **env);
int		execve_start_cmd2(t_pipex *pipex, char **env);
int		main(int argc, char **argv, char **env);
void	init_pipe(t_pipex *pipex, char **argv, char **env, int flag);
void	error(int flag, t_pipex *pipex);
int		check_path(t_pipex *pipex);
char	*where_command_in_path(t_pipex *pipex, int flag);
void	fork_process(t_pipex *pipex, char **env);
void	free_pipex(t_pipex *pipex);
#endif
