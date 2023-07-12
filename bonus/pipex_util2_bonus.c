/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util2_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/12 22:15:13 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/12 22:15:15 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"
#include "libft.h"

void	close_pipe(t_pipex *pipex, int flag)
{
	int	i;

	i = -1;
	while (++i < pipex->pipe_num)
	{
		if (i == flag - 1)
		{
			if (close(pipex->fildes[i][WRITE]) == -1)
				error(0, NULL);
		}
		else if (i == flag)
		{
			if (close(pipex->fildes[i][READ]) == -1)
				error(0, NULL);
		}
		else
		{
			if (close(pipex->fildes[i][READ]) == -1)
				error(0, NULL);
			if (close(pipex->fildes[i][WRITE]) == -1)
				error(0, NULL);
		}
	}
}

void	init_pipe(t_pipex *pipex)
{
	int	i;

	i = -1;
	pipex->fildes = malloc((pipex->pipe_num) * sizeof(int *));
	if (pipex->fildes == NULL)
		error(0, NULL);
	while (++i < pipex->pipe_num)
	{
		pipex->fildes[i] = malloc(2 * sizeof(int));
		if (pipex->fildes[i] == NULL)
			error(0, NULL);
		if (pipe(pipex->fildes[i]) == -1)
			error(0, NULL);
	}
	i = -1;
}
