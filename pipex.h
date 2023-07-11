/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/10 20:33:20 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/10 20:33:20 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <unistd.h>
# define READ 0
# define WRITE 1
# define STDIN 0
# define STDOUT 1
# define STDERR 2

typedef struct  s_pipex
{
    char    **cmd1;
    char    **cmd2;
    char    infile;
    char    outfile;
    int     fildes[2];
    char    **env;
    char    *path;
    pid_t   pid;
}   t_pipex;

#endif
