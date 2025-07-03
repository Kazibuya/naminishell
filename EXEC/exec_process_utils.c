/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_process_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 02:13:10 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 02:13:10 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	process_pipe(t_exec *exec)
{
	if (exec->has_next)
	{
		if (pipe(exec->pipe_fd) == -1)
		{
			perror("pipe");
			return (1);
		}
	}
	else
	{
		exec->pipe_fd[0] = -1;
		exec->pipe_fd[1] = -1;
	}
	return (0);
}
