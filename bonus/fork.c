/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:46:40 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/22 22:46:43 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"
#include "libft.h"
#include <sys/wait.h>

int	execve_start_first(t_pipex *pipex, char **env)
{
	init_pipex(pipex, 1);
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("pipex: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (dup2(pipex->fildes[pipex->num][WRITE], STDOUT) == -1)
		error(0, NULL);
	if (dup2(pipex->infile, STDIN) == -1)
		error(0, NULL);
	if (execve(pipex->path, pipex->cmd, env) == -1)
		error(0, NULL);
	return (0);
}

int	execve_start_last(t_pipex *pipex, char **env)
{
	init_pipex(pipex, 2);
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("pipex: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (dup2(pipex->fildes[pipex->num - 1][READ], STDIN) == -1)
		error(0, NULL);
	if (dup2(pipex->outfile, STDOUT) == -1)
		error(0, NULL);
	if (execve(pipex->path, pipex->cmd, env) == -1)
		error(0, NULL);
	return (0);
}

int	execve_start_cmd(t_pipex *pipex, char **env)
{
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("pipex: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (dup2(pipex->fildes[pipex->num - 1][READ], STDIN) == -1)
		error(0, NULL);
	if (dup2(pipex->fildes[pipex->num][WRITE], STDOUT) == -1)
		error(0, NULL);
	if (execve(pipex->path, pipex->cmd, env) == -1)
		error(0, NULL);
	return (0);
}

void	fork_process(t_pipex *pipex, char **env)
{
	int	path_idx;

	pipex->cmd = ft_split(pipex->argv[pipex->num + 2], ' ');
	if (pipex->cmd == NULL)
		error(0, NULL);
	pipex->env = env;
	path_idx = check_path(pipex);
	pipex->env = ft_split(&env[path_idx][5], ':');
	if (pipex->env == NULL)
		error(0, NULL);
	if (path_idx == -1)
		error(0, NULL);
	if (pipex->num == 0)
		execve_start_first(pipex, env);
	else if (pipex->num == pipex->pipe_num)
		execve_start_last(pipex, env);
	else
		execve_start_cmd(pipex, env);
}

void	fork_start(t_pipex *pipex, char **env)
{
	while (++pipex->num < pipex->pipe_num)
	{
		pipex->pid2 = fork();
		if (pipex->pid2 == -1)
			error(0, NULL);
		if (pipex->pid2 == 0)
			fork_process(pipex, env);
	}
	fork_process(pipex, env);
}
