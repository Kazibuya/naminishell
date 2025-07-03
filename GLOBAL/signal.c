/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 03:35:27 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 03:35:27 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	sig_int_fork(int n)
{
	if (n == SIGINT)
	{
		write(1, "^C\n", 3);
		g_exit = 130;
	}
}

void	sig_int(int n)
{
	if (n == SIGINT)
	{
		write(1, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		g_exit = 130;
	}
}

void	sig_quit(int n)
{
	if (n == SIGQUIT)
	{
		write(1, "Quit\n", 5);
		rl_redisplay();
		g_exit = 131;
	}
}
