/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 02:44:54 by namichel          #+#    #+#             */
/*   Updated: 2025/05/24 11:20:08 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	open_minishedd_heredoc(char **file)
{
	char	buffer[64];
	int		fd_rand;
	int		i;
	char	c;
	int		fd;

	ft_memcpy(buffer, "/tmp/.minishell_", 15);
	fd_rand = open("/dev/random", O_RDONLY);
	i = 0;
	while (i != 15)
	{
		read(fd_rand, &c, 1);
		if (ft_isalnum(c))
		{
			buffer[15 + i] = c;
			++i;
		}
	}
	buffer[29] = '\0';
	*file = ft_strdup(buffer);
	fd = open(buffer, O_CREAT | O_RDWR | O_TRUNC, 0644);
	close(fd_rand);
	return (fd);
}

static int	sign_heredoc(int save, char *line, t_inputs *bexpand, char *eof)
{
	if (g_exit == 130)
	{
		dup2(save, 0);
		free_inputs(bexpand);
		bexpand->loop_status = 2;
		return (1);
	}
	if (!line)
	{
		printf("minishell: warning: herdoc eof (wanted `%s')\n", eof);
		return (1);
	}
	return (0);
}

static char	*new_line(char *line, char **envp)
{
	if (g_exit == 131)
		g_exit = 130;
	line = expand(line, envp);
	line = exitval(line);
	if (g_exit == 130)
		g_exit += 1;
	return (line);
}

char	*heredoc(char *eof, t_inputs *bexpand)
{
	char	*line;
	int		fd_here;
	int		save;
	char	*file;

	file = NULL;
	save = dup(0);
	signal(SIGINT, sig_inheredoc);
	line = 0;
	fd_here = open_minishedd_heredoc(&file);
	while (heredoc_cmp(line, eof) == 0)
	{
		print(line, fd_here);
		free_string(&line);
		line = readline(">>>");
		if (sign_heredoc(save, line, bexpand, eof) == 1)
			break ;
		if (bexpand->bexpand != 1)
			line = new_line(line, bexpand->envp);
	}
	close(save);
	signal(SIGINT, sig_int);
	free_string(&line);
	close(fd_here);
	return (file);
}
