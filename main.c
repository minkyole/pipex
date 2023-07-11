/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/10 20:29:21 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/10 20:29:22 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "libft.h"
#include <sys/wait.h>
#include <fcntl.h>
#include <stdio.h>

void error(void)
{
    perror("pipex");
    exit(1);
}

void init_pipe(t_pipex *pipex, char **argv, char **env)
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

int check_path(t_pipex *pipex)
{
    int i;
    int j;

    i = 0;
    while(pipex->env[i])
    {
        j = 0;
        if (ft_strlen(pipex->env[i]) < 6)
            continue;
        if (pipex->env[i][0] == 'P' && pipex->env[i][1] == 'A' &&\
         pipex->env[i][2] == 'T' && pipex->env[i][3] == 'H' && pipex->env[i][4] == '=')
            return (i);
        i++;
    }
    return (-1);
}

char *where_command_in_path(t_pipex *pipex, int flag)
{
    int     i;
    char    *path_temp;
    char    *path_temp2;

    i = 0;
    while (pipex->env[i])
    {
        path_temp = ft_strjoin(pipex->env[i], "/");
        if (flag == 1)
            path_temp2 = ft_strjoin(path_temp, pipex->cmd1[0]);
        else
            path_temp2 = ft_strjoin(path_temp, pipex->cmd2[0]);
        free(path_temp);
        if (access(path_temp2 ,F_OK) == 0)
            return (path_temp2);
        free(path_temp2);
        i++;
    }
    return (NULL);
}

int execve_start_cmd1(t_pipex *pipex)
{
    if (close(pipex->fildes[READ]) == -1)
        error();
    pipex->path = where_command_in_path(pipex, 1);
    if (pipex->path == NULL)
    {
        ft_putstr_fd("pipex: command not found: ", STDERR);
        ft_putstr_fd(pipex->cmd1[0], STDERR);
        ft_putchar_fd('\n', STDERR);
        exit(1);
    }
    if (dup2(pipex->fildes[WRITE], STDOUT) == -1)
        error();
    if (dup2(pipex->infile, STDIN) == -1)
        error();
    if (execve(pipex->path, pipex->cmd1, pipex->env) == -1)
        error();
    return (0);
}

int execve_start_cmd2(t_pipex *pipex)
{
    if (close(pipex->fildes[WRITE]) == -1)
        error();
    if (dup2(pipex->fildes[READ], STDIN) == -1)
        error();
    if (dup2(pipex->outfile, STDOUT) == -1)
        error();
    pipex->path = where_command_in_path(pipex, 2);
    if (pipex->path == NULL)
    {
        ft_putstr_fd("pipex: command not found: ", STDERR);
        ft_putstr_fd(pipex->cmd2[0], STDERR);
        ft_putchar_fd('\n', STDERR);
        exit(1);
    }
    if (execve(pipex->path, pipex->cmd2, pipex->env) == -1)
        error();
    return (0);
}

int main(int argc, char **argv, char **env)
{
    t_pipex pipex;
    int path_idx;
    int stat_loc;

    if (argc != 5)
    {
        ft_putstr_fd("pipex: input error\n", STDERR);
        exit (1);
    }
    init_pipe(&pipex, argv, env);
    if (pipe(pipex.fildes) == -1)
        error();
    path_idx = check_path(&pipex);
    if (path_idx == -1)
        error();
    pipex.env = ft_split(&pipex.env[path_idx][5], ':');
    pipex.pid = fork();
    if (pipex.pid == -1)
        error();
    if (pipex.pid == 0)
        execve_start_cmd1(&pipex);
    else
    {
        pipex.pid = fork();
        if (pipex.pid == -1)
            error();
        if (pipex.pid == 0)
            execve_start_cmd2(&pipex);
        else
        {
            waitpid(0, &stat_loc, 0);
            ft_printf("test\n");
            ft_printf("test\n");
            ft_printf("test\n");
            ft_printf("test\n");
        }
    }
    return (0);
}
