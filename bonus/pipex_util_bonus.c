/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:47:09 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/22 22:47:11 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "pipex_bonus.h"
#include <fcntl.h>
#include <stdio.h>

void	error(int flag, t_pipex *pipex)
{
	if (flag == 0)
	{
		perror ("pipex");
		exit (1);
	}
	else
	{
		ft_putstr_fd("pipex: ", STDERR);
		ft_putstr_fd(pipex->argv[flag], STDERR);
		ft_putstr_fd(": ", STDERR);
		perror (NULL);
		exit (1);
	}
}

void	init_pipex(t_pipex *pipex, char **env, int flag)
{
	if (flag == 1)
	{
		pipex->infile = open(pipex->argv[1], O_RDONLY);
		if (pipex->infile == -1)
			error(1, pipex);
	}
	else if (flag == 2 && pipex->here_doc == 1)
	{
		pipex->outfile = open(pipex->argv[pipex->pipe_num + 3], \
		O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (pipex->outfile == -1)
			error(4, pipex);
	}
	else if (flag == 2 && pipex->here_doc == 0)
	{
		pipex->outfile = open(pipex->argv[pipex->pipe_num + 3], \
		O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (pipex->outfile == -1)
			error(4, pipex);
	}
	else
	{
		pipex->cmd = ft_split(pipex->argv[pipex->num + 2], ' ');
		pipex->env = env;
	}
}

int	check_path(t_pipex *pipex)
{
	int	i;
	int	j;

	i = 0;
	while (pipex->env[i])
	{
		j = 0;
		if (ft_strlen(pipex->env[i]) < 6)
			continue ;
		if (pipex->env[i][0] == 'P' && pipex->env[i][1] == 'A' && \
		pipex->env[i][2] == 'T' && pipex->env[i][3] == 'H' && \
		pipex->env[i][4] == '=')
			return (i);
		i++;
	}
	return (-1);
}

char	*where_command_in_path(t_pipex *pipex)
{
	int		i;
	char	*path_temp;
	char	*path_temp2;

	i = 0;
	while (pipex->env[i])
	{
		path_temp = ft_strjoin(pipex->env[i], "/");
		path_temp2 = ft_strjoin(path_temp, pipex->cmd[0]);
		free(path_temp);
		if (access(path_temp2, F_OK) == 0)
			return (path_temp2);
		free(path_temp2);
		i++;
	}
	return (NULL);
}

void	free_pipex(t_pipex *pipex)
{
	int	i;

	i = -1;
	while (pipex->cmd[++i])
		free(pipex->cmd[i]);
	i = -1;
	while (pipex->env[++i])
		free(pipex->env[i]);
	free(pipex->cmd);
	free(pipex->env);
}
