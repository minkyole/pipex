/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:46:05 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/22 22:46:07 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "pipex.h"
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

char	*check_cmd_is_path(t_pipex *pipex, int flag)
{
	char	*cmd;

	if (flag == 1)
		cmd = pipex->cmd1[0];
	else
		cmd = pipex->cmd2[0];
	if (!(ft_strncmp(cmd, "/", 1) == 0 || \
	ft_strncmp(cmd, "./", 2) == 0 || \
	ft_strncmp(cmd, "../", 3) == 0))
		return (0);
	else
	{
		if ((access(cmd, F_OK) != 0) || (access(cmd, X_OK) != 0))
		{
			ft_putstr_fd("pipex: ", STDERR);
			ft_putstr_fd(cmd, STDERR);
			ft_putstr_fd(": ", STDERR);
			perror(NULL);
			exit(1);
		}
		return (cmd);
	}
	return (0);
}

char	*where_command_in_path(t_pipex *pipex, int flag)
{
	int		i;
	char	*path_temp;
	char	*path_temp2;

	i = 0;
	if (check_cmd_is_path(pipex, flag) != NULL)
		return (check_cmd_is_path(pipex, flag));
	while (pipex->env[i])
	{
		path_temp = ft_strjoin(pipex->env[i], "/");
		if (path_temp == NULL)
			error(0, NULL);
		if (flag == 1)
			path_temp2 = ft_strjoin(path_temp, pipex->cmd1[0]);
		else
			path_temp2 = ft_strjoin(path_temp, pipex->cmd2[0]);
		if (path_temp2 == NULL)
			error(0, NULL);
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
	while (pipex->cmd1[++i])
		free(pipex->cmd1[i]);
	i = -1;
	while (pipex->cmd2[++i])
		free(pipex->cmd2[i]);
	i = -1;
	while (pipex->env[++i])
		free(pipex->env[i]);
	free(pipex->cmd1);
	free(pipex->cmd2);
	free(pipex->env);
}
