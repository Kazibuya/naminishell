/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 05:10:46 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 17:25:40 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	fork_needed(t_cmd *command)
{
	if (!command->next && is_builtin(command))
		return (0);
	return (1);
}

int	open_redirections(t_cmd *cmd)
{
	if (cmd->in.file)
	{
		cmd->in.fd = open(cmd->in.file, cmd->in.flag);
		if (cmd->in.fd == -1)
		{
			g_exit = 1;
			return (1);
		}
	}
	if (cmd->out.file)
	{
		cmd->out.fd = open(cmd->out.file, cmd->out.flag, 0644);
		if (cmd->out.fd == -1)
		{
			if (cmd->in.fd > -1)
				close(cmd->in.fd);
			g_exit = 1;
			return (1);
		}
	}
	return (0);
}

void	process_exec(t_inputs *inputs, char ***envp, t_cmd *cmd, t_exec *exec)
{
	while (cmd)
	{
		exec->has_next = (cmd->next != NULL);
		if (process_pipe(exec))
			break ;
		if (process_redirections(cmd, exec))
		{
			cmd = cmd->next;
			continue ;
		}
		exec->need_fork = fork_needed(cmd);
		if (exec->need_fork)
		{
			if (process_in_fork(cmd, exec, inputs, envp))
				break ;
		}
		else
			process_out_of_fork(cmd, exec, inputs, envp);
		exec->prev_pipe_read = exec->pipe_fd[0];
		cmd = cmd->next;
	}
}

void	exec_cmd(t_inputs *inputs, char ***envp)
{
	t_cmd	*cmd;
	t_exec	exec;

	cmd = inputs->cmds;
	setup_exec(&exec, inputs->size_pipe);
	process_exec(inputs, envp, cmd, &exec);
	close_exec(&exec);
}
