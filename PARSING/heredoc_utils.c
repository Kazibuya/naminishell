/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 04:53:35 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 04:53:35 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	heredoc_cmp(char *s1, char *s2)
{
	if (s1 == 0 || s2 == 0)
		return (0);
	while (*s1 && *s2 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	if (*s1 == 0 && *s2 == 0)
		return (1);
	return (0);
}

void	print(char *line, int fd)
{
	if (line == 0)
		return ;
	write(fd, line, ft_strlen(line));
	write(fd, "\n", 1);
}

void	sig_inheredoc(int n)
{
	if (n == SIGINT)
	{
		close(0);
		printf(">>>^C\n");
		g_exit = 130;
	}
}
