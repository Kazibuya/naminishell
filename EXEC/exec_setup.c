/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_setup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 03:18:30 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 03:18:30 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	apply_redirections(t_cmd *cmd)
{
	if (cmd->in.fd > -1)
	{
		if (dup2(cmd->in.fd, STDIN_FILENO) == -1)
			perror("dup2 infile");
		close(cmd->in.fd);
		cmd->in.fd = -1;
	}
	if (cmd->out.fd > -1)
	{
		if (dup2(cmd->out.fd, STDOUT_FILENO) == -1)
			perror("dup2 outfile");
		close(cmd->out.fd);
		cmd->out.fd = -1;
	}
}

void	close_all_fds(int prev_pipe_read, int pipe_fd[2])
{
	if (prev_pipe_read != -1)
		close(prev_pipe_read);
	if (pipe_fd[0] != -1)
		close(pipe_fd[0]);
	if (pipe_fd[1] != -1)
		close(pipe_fd[1]);
}

void	wait_all(pid_t *pids, int count, int tmp_exit)
{
	int	status;
	int	i;

	i = 0;
	signal(SIGINT, sig_int_fork);
	signal(SIGQUIT, sig_quit);
	while (i < count)
	{
		if (waitpid(pids[i], &status, 0) == -1)
		{
			perror("waitpid");
			i++;
			continue ;
		}
		if (WIFEXITED(status))
			g_exit = WEXITSTATUS(status);
		i++;
	}
	if (tmp_exit != -3)
		g_exit = tmp_exit;
	signal(SIGINT, sig_int);
	signal(SIGQUIT, SIG_IGN);
}

void	setup_exec(t_exec *exec, int size)
{
	exec->pids_count = 0;
	exec->size = size;
	exec->tmp_exit = -3;
	exec->pids = malloc(sizeof(pid_t) * (size));
	if (!exec->pids)
		return ;
	exec->prev_pipe_read = -1;
	exec->stdin_cpy = dup(STDIN_FILENO);
	exec->stdout_cpy = dup(STDOUT_FILENO);
	exec->devnull = open("/dev/null", O_RDONLY);
}

void	close_exec(t_exec *exec)
{
	close(exec->devnull);
	close(exec->stdin_cpy);
	close(exec->stdout_cpy);
	if (exec->prev_pipe_read != -1)
		close(exec->prev_pipe_read);
	wait_all(exec->pids, exec->size, exec->tmp_exit);
	free(exec->pids);
}
