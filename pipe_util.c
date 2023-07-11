/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_util.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/11 19:55:03 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/11 19:55:04 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "pipex.h"
#include <fcntl.h>
#include <stdio.h>

void	error(void)
{
	perror ("pipex");
	exit (1);
}

void	init_pipe(t_pipex *pipex, char **argv, char **env)
{
	pipex->infile = open(argv[1], O_RDONLY);
	if (pipex->infile == -1)
		error();
	pipex->cmd1 = ft_split(argv[2], ' ');
	pipex->cmd2 = ft_split(argv[3], ' ');
	pipex->outfile = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (pipex->outfile == -1)
		error();
	pipex->env = env;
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

char	*where_command_in_path(t_pipex *pipex, int flag)
{
	int		i;
	char	*path_temp;
	char	*path_temp2;

	i = 0;
	while (pipex->env[i])
	{
		path_temp = ft_strjoin(pipex->env[i], "/");
		if (flag == 1)
			path_temp2 = ft_strjoin(path_temp, pipex->cmd1[0]);
		else
			path_temp2 = ft_strjoin(path_temp, pipex->cmd2[0]);
		free(path_temp);
		if (access(path_temp2, F_OK) == 0)
			return (path_temp2);
		free(path_temp2);
		i++;
	}
	return (NULL);
}
