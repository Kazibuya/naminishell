/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin_or_not.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 03:22:09 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 03:22:09 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	exec_builtin(t_cmd *command, char ***envp, t_inputs *inputs)
{
	if (!command->arg)
		return (0);
	else if (ft_strcmp(command->arg[0], "pwd"))
		return (pwd(*envp));
	else if (ft_strcmp(command->arg[0], "echo"))
		return (echo(command));
	else if (ft_strcmp(command->arg[0], "env"))
		return (env(*envp));
	else if (ft_strcmp(command->arg[0], "export") && !command->arg[1])
		return (export_nothing(*envp));
	else if (ft_strcmp(command->arg[0], "export"))
		return (export(command, envp, 0, 0));
	else if (ft_strcmp(command->arg[0], "unset"))
		return (unset(command, envp));
	else if (ft_strcmp(command->arg[0], "cd"))
		return (cd(command, envp));
	else if (ft_strcmp(command->arg[0], "exit"))
		return (verif_exit(command, inputs));
	return (0);
	
}

int	is_builtin(t_cmd *command)
{
	if (!command->arg)
		return (1);
	else if (ft_strcmp(command->arg[0], "pwd"))
		return (1);
	else if (ft_strcmp(command->arg[0], "echo"))
		return (1);
	else if (ft_strcmp(command->arg[0], "env"))
		return (1);
	else if (ft_strcmp(command->arg[0], "export"))
		return (1);
	else if (ft_strcmp(command->arg[0], "unset"))
		return (1);
	else if (ft_strcmp(command->arg[0], "cd"))
		return (1);
	else if (ft_strcmp(command->arg[0], "exit"))
		return (1);
	return (0);
}

void	exec_out_fork(t_cmd *command, char ***envp, t_inputs *inputs, int *t_ex)
{
	if (is_builtin(command))
		*t_ex = exec_builtin(command, envp, inputs);
	else
	{
		if (access(command->cmd, X_OK) == 0)
			execve(command->cmd, command->arg, *envp);
		*t_ex = failure(command->arg[0]);
	}
}

void	exec_in_fork(t_cmd *command, char ***envp, t_inputs *inputs)
{
	if (is_builtin(command))
	{
		g_exit = exec_builtin(command, envp, inputs);
		free_tab(envp);
		free_inputs(inputs);
		rl_clear_history();
		exit (g_exit);
	}
	else
	{
		if (access(command->cmd, X_OK) == 0)
		{
			execve(command->cmd, command->arg, *envp);
		}
		g_exit = failure(command->arg[0]);
		rl_clear_history();
		free_inputs(inputs);
		free_tab(envp);
		exit(g_exit);
	}
}
