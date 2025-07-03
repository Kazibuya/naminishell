/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 23:43:10 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 19:17:19 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../minishell.h"

t_cmd	*new_cmd(void)
{
	t_cmd	*new;

	new = ft_calloc(sizeof(t_cmd) * 1, 1);
	if (!new)
		return (NULL);
	new->next = 0;
	new->cmd = 0;
	new->arg = 0;
	new->in.file = 0;
	new->in.flag = 0;
	new->in.eof = 0;
	new->in.fd = -2;
	new->out.fd = -2;
	new->out.eof = 0;
	new->out.flag = 0;
	new->out.file = 0;
	return (new);
}

int	next_cmd(t_cmd **ptr)
{
	if ((*ptr)->next == 0)
		return (0);
	*ptr = (*ptr)->next;
	return (1);
}

t_cmd	*init_cmd(t_inputs *inputs)
{
	t_cmd	*ptr;

	ptr = new_cmd();
	if (!ptr)
		return (NULL);
	inputs->cmds = ptr;
	return (ptr);
}

void	end_cmd_settings(char **split, t_inputs *inputs)
{
	inputs->size_pipe = pipe_count(inputs->cmds);
	free_tab(&split);
}

int	set_cmd(t_inputs *inputs, char **split, int ret, int i)
{
	t_cmd	*ptr;

	ptr = init_cmd(inputs);
	if (!ptr)
		return (0);
	while (split[i])
	{
		ret = handle_redirections(split, ptr, &i, inputs);
		if (ret == -1 || inputs->cmds == 0)
			return (0);
		if (ret == 1)
			continue ;
		ret = handle_pipes(split, &i, inputs, &ptr);
		if (ret == -1)
			return (0);
		if (ret == 1)
			continue ;
		ret = handle_arguments(&split, &i, inputs, ptr);
		if (ret == -1)
			return (0);
		if (ret == 1)
			continue ;
	}
	end_cmd_settings(split, inputs);
	return (0);
}
