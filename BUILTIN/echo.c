/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 06:37:53 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 17:49:52 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	echo_cmd(char **command)
{
	int	i;

	i = 0;
	while (command[i])
	{
		ft_putstr_fd(command[i], 1);
		if (command[i + 1] != NULL)
			write(1, " ", 1);
		i++;
	}
}

void	check_echo_arg(t_cmd *cmd, int i, int y)
{
	while (cmd->arg[i] && cmd->arg[i][0] == '-' && cmd->arg[i][1] == 'n')
	{
		y = 2;
		if (cmd->arg[i][0] == '-' && cmd->arg[i][1] == 'n')
		{
			while (cmd->arg[i][y] == 'n')
				y++;
			if (cmd->arg[i][y] == '\0')
				i++;
			else
			{
				echo_cmd(&(cmd->arg[i]));
				if (i == 1)
					write(1, "\n", 1);
				return ;
			}
		}
	}
	if (y == 0)
	{
		echo_cmd(&(cmd->arg[1]));
		write(1, "\n", 1);
	}
	else
		echo_cmd(&(cmd->arg[i]));
}

int	echo(t_cmd *command)
{
	if (command->arg[1] != 0)
		check_echo_arg(command, 1, 0);
	else
	{
		write(1, "\n", 1);
		return (EXIT_SUCCESS);
	}
	return (EXIT_SUCCESS);
}
