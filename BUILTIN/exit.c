/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 22:02:58 by lviravon          #+#    #+#             */
/*   Updated: 2025/05/29 18:41:48 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

unsigned long long	ft_atoull(const char *nptr, int i, long long result,
		int neg)
{
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			neg *= -1;
		i++;
	}
	if (!(nptr[i] >= '0' && nptr[i] <= '9'))
		return (2);
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		if (neg == 1)
		{
			if (result > (LLONG_MAX - (nptr[i] - '0')) / 10)
				return (2);
		}
		else if (-result < ((LLONG_MIN + (nptr[i] - '0'))) / 10)
			return (2);
		result = (nptr[i++] - '0') + (result * 10);
	}
	if (nptr[i] != '\0')
		return (2);
	return ((unsigned long long)result * neg);
}

static int	verif_arg(t_cmd *cmd)
{
	int					i;
	unsigned long long	value;

	i = 0;
	if (cmd->arg[1][i] == '+' || cmd->arg[1][i] == '-')
		i++;
	while (cmd->arg[1][i])
	{
		if (!ft_isdigit(cmd->arg[1][i]))
		{
			g_exit = -2;
			return (-2);
		}
		i++;
	}
	if (ft_strcmp(cmd->arg[1], "2"))
		return ((unsigned char)2);
	value = ft_atoull(cmd->arg[1], 0, 0, 1);
	if (value == 2)
	{
		g_exit = -2;
		return (-2);
	}
	return ((unsigned char)value);
}

static int	count_args(t_cmd *cmd)
{
	int	count;

	count = 0;
	while (cmd->arg[count])
		count++;
	return (count);
}

int	b_exit(t_cmd *cmd, t_inputs *inputs)
{
	int	get_exit;

	(void)(*inputs);
	if (count_args(cmd) >= 3)
		get_exit = -1;
	else
	{
		get_exit = verif_arg(cmd);
		if (get_exit == -2)
		{
			ft_putstr_fd("exit : ", 2);
			ft_putstr_fd(cmd->arg[1], 2);
			ft_putstr_fd(" : numeric argument required\n", 2);
			g_exit = 2;
			return (g_exit);
		}
	}
	g_exit = get_exit;
	return (g_exit);
}

int	verif_exit(t_cmd *cmd, t_inputs *inputs)
{
	if (cmd->next == NULL)
	{
		if (ft_strcmp(cmd->arg[0], "exit") && cmd->arg[1])
		{
			b_exit(cmd, inputs);
			if (g_exit == -1)
			{
				ft_putstr_fd("exit\nexit : too many arguments\n", 2);
				g_exit = 1;
				return (EXIT_FAILURE);
			}
			else
			{
				inputs->loop_status = 0;
				return (ft_putstr_fd("exit\n", 2), g_exit);
			}
		}
		else if (ft_strcmp(cmd->arg[0], "exit") && !cmd->arg[1])
		{
			ft_putstr_fd("exit\n", 2);
			inputs->loop_status = 0;
			return (EXIT_SUCCESS);
		}
	}
	return (EXIT_FAILURE);
}
