/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:46:50 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/25 21:33:55 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"
#include "libft.h"
#include <sys/wait.h>

void	here_doc_input(t_pipex *pipex)
{
	char	*buf;

	while (1)
	{
		ft_printf ("> ");
		buf = get_next_line(STDIN);
		if (buf == NULL)
			break ;
		if (ft_strncmp(pipex->argv[2], buf, \
		(unsigned int)ft_strlen(pipex->argv[2])) == 0 && \
		buf[ft_strlen(pipex->argv[2])] == '\n')
		{
			free(buf);
			break ;
		}
		ft_putstr_fd(buf, pipex->fildes[0][WRITE]);
		free(buf);
	}
	pipex->num = 0;
	pipex->here_doc = 1;
}

void	pipex_init(t_pipex *pipex, char **argv, int argc)
{
	if (argc < 5 || (argc < 6 && ft_strncmp(argv[1], "here_doc", 9) == 0))
	{
		ft_putstr_fd("pipex: input error\n", STDERR);
		exit (1);
	}
	pipex->num = -1;
	pipex->argv = argv;
	pipex->pipe_num = argc - 4;
	pipex->here_doc = 0;
}

int	main(int argc, char **argv, char **env)
{
	t_pipex	pipex;

	pipex_init(&pipex, argv, argc);
	init_pipe(&pipex);
	if (ft_strncmp(argv[1], "here_doc", 9) == 0)
		here_doc_input(&pipex);
	while (++pipex.num <= pipex.pipe_num)
	{
		pipex.pid2 = fork();
		if (pipex.pid2 == -1)
			error(0, NULL);
		if (pipex.pid2 == 0)
			fork_process(&pipex, env);
	}
	close_pipe(&pipex, -1);
	while (wait(&pipex.stat_loc) != -1)
		;
	free_pipe(&pipex);
	return (0);
}
