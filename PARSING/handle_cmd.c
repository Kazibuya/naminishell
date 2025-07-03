/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:22:00 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 08:22:00 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	prep_arg(char ***split, int *i, t_inputs *inputs)
{
	(*split)[*i] = verif_quote((*split)[*i], inputs);
	if (ft_strcmp((*split)[*i], ""))
	{
		(*i)++;
		return (1);
	}
	dup_quote((*split), *i);
	if (inputs->split == 1)
		*split = new_split_((*split), *i, 0, 0);
	if (!(*split)[*i])
	{
		free_tab(split);
		return (-1);
	}
	return (0);
}

int	finalize_argument(char **split, int *i, char **envp, t_cmd *ptr)
{
	cmd_dup(split, envp, i, ptr);
	return (1);
}

int	handle_pipes(char **split, int *i, t_inputs *inputs, t_cmd **ptr)
{
	int	tmp;

	if (split[*i] && ft_strcmp(split[*i], "|") && ++(*i))
	{
		tmp = push_cmd(*i, split, inputs, ptr);
		if (tmp == 0)
			return (-1);
		else if (tmp == 1)
			return (1);
	}
	return (0);
}

int	handle_arguments(char ***split, int *i, t_inputs *inputs, t_cmd *ptr)
{
	int	tmp;

	tmp = prep_arg(split, i, inputs);
	if (tmp == -1)
		return (-1);
	if (tmp == 1)
		return (1);
	finalize_argument(*split, i, inputs->envp, ptr);
	return (0);
}

int	handle_redirections(char **split, t_cmd *ptr, int *i, t_inputs *inputs)
{
	if (split[*i] && split[*i + 1] && is_redirections(split[*i]))
	{
		if (fill_infos(split, ptr, i, inputs) == -1)
			return (-1);
		return (1);
	}
	return (0);
}
