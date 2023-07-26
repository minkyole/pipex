/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:45:53 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/22 22:45:56 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "libft.h"
#include <sys/wait.h>
#include <fcntl.h>

void	init_pipe(t_pipex *pipex, char **argv, char **env, int flag)
{
	if (flag == 1)
	{
		pipex->infile = open(argv[1], O_RDONLY);
		if (pipex->infile == -1)
			error(1, pipex);
	}
	else if (flag == 2)
	{
		pipex->outfile = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (pipex->outfile == -1)
			error(4, pipex);
	}
	else
	{
		pipex->cmd1 = ft_split(argv[2], ' ');
		if (pipex->cmd1 == NULL)
			error(0, NULL);
		pipex->cmd2 = ft_split(argv[3], ' ');
		if (pipex->cmd2 == NULL)
			error(0, NULL);
		pipex->env = env;
		pipex->argv = argv;
	}
}

int	execve_start_cmd1(t_pipex *pipex, char **env)
{
	init_pipe(pipex, pipex->argv, env, 1);
	pipex->path = where_command_in_path(pipex, 1);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("pipex: ", STDERR);
		ft_putstr_fd(pipex->cmd1[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (close(pipex->fildes[READ]) == -1)
		error(0, NULL);
	if (dup2(pipex->fildes[WRITE], STDOUT) == -1)
		error(0, NULL);
	if (dup2(pipex->infile, STDIN) == -1)
		error(0, NULL);
	if (execve(pipex->path, pipex->cmd1, env) == -1)
		error(0, NULL);
	return (0);
}

int	execve_start_cmd2(t_pipex *pipex, char **env)
{
	init_pipe(pipex, pipex->argv, env, 2);
	if (close(pipex->fildes[WRITE]) == -1)
		error(0, NULL);
	if (dup2(pipex->fildes[READ], STDIN) == -1)
		error(0, NULL);
	if (dup2(pipex->outfile, STDOUT) == -1)
		error(0, NULL);
	pipex->path = where_command_in_path(pipex, 2);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("pipex: ", STDERR);
		ft_putstr_fd(pipex->cmd2[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (execve(pipex->path, pipex->cmd2, env) == -1)
		error(0, NULL);
	return (0);
}

void	fork_process(t_pipex *pipex, char **env)
{
	int	stat_loc;

	pipex->pid1 = fork();
	if (pipex->pid1 == -1)
		error(0, NULL);
	if (pipex->pid1 == 0)
		execve_start_cmd1(pipex, env);
	else
	{
		pipex->pid2 = fork();
		if (pipex->pid2 == -1)
			error(0, NULL);
		if (pipex->pid2 == 0)
			execve_start_cmd2(pipex, env);
		else
		{
			close(pipex->fildes[READ]);
			close(pipex->fildes[WRITE]);
			wait(&stat_loc);
			wait(&stat_loc);
		}
	}
}

int	main(int argc, char **argv, char **env)
{
	t_pipex	pipex;
	int		path_idx;

	if (argc != 5)
	{
		ft_putstr_fd("pipex: input error\n", STDERR);
		exit (1);
	}
	init_pipe(&pipex, argv, env, 0);
	if (pipe(pipex.fildes) == -1)
		error(0, NULL);
	path_idx = check_path(&pipex);
	if (path_idx == -1)
		error(0, NULL);
	pipex.env = ft_split(&pipex.env[path_idx][5], ':');
	if (pipex.env == NULL)
		error(0, NULL);
	fork_process(&pipex, env);
	free_pipex(&pipex);
	return (0);
}
