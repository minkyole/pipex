/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/12 03:13:33 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/12 03:13:35 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"
#include "libft.h"
#include <sys/wait.h>

int hear_doc_start(int argc, char **argv, char **env)
{
	t_pipex	pipex;
	int		stat_loc;

	if (argc < 6)
	{
		ft_putstr_fd("pipex: input error\n", STDERR);
		exit (1);
	}
	pipex.argv = argv;
	pipex.pipe_num = argc - 5;
	init_pipe(&pipex);
	pipex.pid1 = fork();
	if (pipex.pid1 == -1)
		error(0, NULL);
	if (pipex.pid1 != 0)
	{
		close_pipe(&pipex, -1);
		while (++pipex.num <= pipex.pipe_num)
			wait(&stat_loc);
	}
	else
		fork_start(&pipex, env);
	return (0);
}

//     ./pipex here_doc LIMITER cmd cmd1 file
//     cmd << LIMITER | cmd1 >> file

int	main(int argc, char **argv, char **env)
{
	t_pipex	pipex;
	int		stat_loc;

	pipex.num = -1;
	if (ft_strncmp(argv[1], "hear_doc", 9) == 0)
		hear_doc_start(argc, argv, env);
	if (argc < 5)
	{
		ft_putstr_fd("pipex: input error\n", STDERR);
		exit (1);
	}
	pipex.argv = argv;
	pipex.pipe_num = argc - 4;
	init_pipe(&pipex);
	pipex.pid1 = fork();
	if (pipex.pid1 == -1)
		error(0, NULL);
	if (pipex.pid1 != 0)
	{
		close_pipe(&pipex, -1);
		while (++pipex.num <= pipex.pipe_num)
			wait(&stat_loc);
	}
	else
		fork_start(&pipex, env);
	return (0);
}
