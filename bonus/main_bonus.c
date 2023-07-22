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

void	here_doc_input(t_pipex *pipex)
{
	char *buf;

	while(1)
	{
		buf = get_next_line(STDIN);
		if (ft_strncmp(pipex->argv[2], buf, \
		(unsigned int)ft_strlen(pipex->argv[2])) == 0 && \
		buf[ft_strlen(pipex->argv[2])] == '\n')
			break ;
		ft_putstr_fd(buf, pipex->fildes[0][WRITE]);

	}
}

int here_doc_start(int argc, char **argv, char **env)
{
	t_pipex	pipex;
	int		stat_loc;

	if (argc < 6)
	{
		ft_putstr_fd("pipex: input error\n", STDERR);
		exit (1);
	}
	pipex.hear_doc = 1;
	pipex.argv = argv;
	pipex.pipe_num = argc - 4;
	init_pipe(&pipex);
	pipex.pid1 = fork();
	if (pipex.pid1 == -1)
		error(0, NULL);
	if (pipex.pid1 != 0)
	{
		close_pipe(&pipex, -1);
		wait(&stat_loc);
		while (++pipex.num + 1 < pipex.pipe_num)
			wait(&stat_loc);
	}
	else
	{
		here_doc_input(&pipex);
		fork_start(&pipex, env);
	}

	return (0);
}

//     ./pipex here_doc LIMITER cmd cmd1 file
//     cmd << LIMITER | cmd1 >> file

int	main(int argc, char **argv, char **env)
{
	t_pipex	pipex;
	int		stat_loc;

	pipex.num = -1;
	pipex.hear_doc = 0;
	if (ft_strncmp(argv[1], "here_doc", 9) == 0)
		here_doc_start(argc, argv, env);
	else
	{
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
	}
	return (0);
}
