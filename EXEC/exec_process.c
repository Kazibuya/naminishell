/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_child.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 02:10:08 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 02:10:08 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	process_redirections(t_cmd *cmd, t_exec *exec)
{
	if (open_redirections(cmd))
	{
		perror("redirections");
		g_exit = 1;
		close_all_fds(exec->prev_pipe_read, exec->pipe_fd);
		exec->prev_pipe_read = exec->devnull;
		return (1);
	}
	return (0);
}

void	process_child(t_cmd *cmd, t_exec *exec, t_inputs *inputs, char ***envp)
{
	if (exec->prev_pipe_read != -1)
		dup2(exec->prev_pipe_read, STDIN_FILENO);
	if (exec->pipe_fd[1] != -1)
		dup2(exec->pipe_fd[1], STDOUT_FILENO);
	if (exec->pipe_fd[0] != -1)
		close(exec->pipe_fd[0]);
	apply_redirections(cmd);
	free(exec->pids);
	close_all_fds(exec->prev_pipe_read, exec->pipe_fd);
	close(exec->stdout_cpy);
	close(exec->stdin_cpy);
	close(exec->devnull);
	exec_in_fork(cmd, envp, inputs);
	exit(EXIT_FAILURE);
}

void	process_in_parent(t_cmd *cmd, t_exec *exec)
{
	if (cmd->in.fd != -2)
		close(cmd->in.fd);
	if (cmd->out.fd != -2)
		close(cmd->out.fd);
	if (exec->pids_count < exec->size)
		exec->pids[exec->pids_count++] = exec->child;
	else
		ft_putstr_fd("Too many process\n", 2);
	if (exec->prev_pipe_read != -1)
		close(exec->prev_pipe_read);
	if (exec->pipe_fd[1] != -1)
		close(exec->pipe_fd[1]);
}

void	process_out_of_fork(t_cmd *cmd, t_exec *exec, t_inputs *in,
		char ***envp)
{
	if (exec->prev_pipe_read != -1)
	{
		dup2(exec->prev_pipe_read, STDIN_FILENO);
		close(exec->prev_pipe_read);
	}
	apply_redirections(cmd);
	exec_out_fork(cmd, envp, in, &exec->tmp_exit);
	if (exec->pipe_fd[1] != -1)
		close(exec->pipe_fd[1]);
	if (!exec->has_next && exec->pipe_fd[0] != -1)
		close(exec->pipe_fd[0]);
	dup2(exec->stdin_cpy, STDIN_FILENO);
	dup2(exec->stdout_cpy, STDOUT_FILENO);
}

int	process_in_fork(t_cmd *cmd, t_exec *exec, t_inputs *inputs, char ***envp)
{
	exec->child = fork();
	if (exec->child == 0)
	{
		signal(SIGINT, sig_int_fork);
		signal(SIGQUIT, sig_quit);
		process_child(cmd, exec, inputs, envp);
	}
	else if (exec->child < 0)
	{
		perror("fork");
		return (1);
	}
	else
		process_in_parent(cmd, exec);
	return (0);
}
