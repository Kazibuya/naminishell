/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:40:12 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 08:40:12 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**concatanate(char **args, char *new)
{
	int		i;
	char	**result;

	i = 0;
	if (args)
	{
		while (args[i])
			i++;
	}
	result = malloc(sizeof(char *) * (i + 2));
	if (!result)
		return (0);
	result[i] = ft_strdup(new);
	if (!result[i])
	{
		free_tab(&result);
		return (0);
	}
	result[i + 1] = NULL;
	while (i--)
		result[i] = args[i];
	free(args);
	return (result);
}

int	not_buitin(char *str)
{
	if (!str)
		return (1);
	else if (ft_strcmp(str, "pwd"))
		return (1);
	else if (ft_strcmp(str, "echo"))
		return (1);
	else if (ft_strcmp(str, "env"))
		return (1);
	else if (ft_strcmp(str, "export"))
		return (1);
	else if (ft_strcmp(str, "unset"))
		return (1);
	else if (ft_strcmp(str, "cd"))
		return (1);
	else if (ft_strcmp(str, "exit"))
		return (1);
	return (0);
}

void	cmd_dup(char **split, char **envp, int *i, t_cmd *ptr)
{
	char	**tmp;

	tmp = 0;
	if (split[*i] && ptr->cmd == 0)
	{
		ptr->cmd = ft_strdup(split[*i]);
		if (!not_buitin(ptr->cmd))
			path(ptr, envp);
	}
	if (split[*i])
		tmp = concatanate(ptr->arg, split[(*i)++]);
	ptr->arg = tmp;
}

void	dup_quote(char **split, int i)
{
	if (ft_strlen(split[i]) == 2 && (ft_strcmp(split[i], "\"\"")
			|| ft_strcmp(split[i], "\'\'")))
	{
		free(split[i]);
		split[i] = ft_strdup("");
	}
	if (ft_strlen(split[i]) == 4 && (ft_strcmp(split[i], "\'\"\"\'")))
	{
		free(split[i]);
		split[i] = ft_strdup("\"\"");
	}
	if (ft_strlen(split[i]) == 4 && (ft_strcmp(split[i], "\"\'\'\"")))
	{
		free(split[i]);
		split[i] = ft_strdup("\'\'");
	}
}

int	push_cmd(int i, char **split, t_inputs *inputs, t_cmd **ptr)
{
	if (!split[i])
	{
		(*ptr)->arg = supre_quote((*ptr)->arg, inputs);
		(*ptr)->arg = skip_voidarg((*ptr)->arg);
		if (!(*ptr)->arg)
		{
			free_tab(&split);
			return (0);
		}
		(*ptr)->arg = concatanate((*ptr)->arg, split[i - 1]);
	}
	else
	{
		(*ptr)->next = new_cmd();
		if (!(*ptr)->next || !next_cmd(ptr))
			return (0);
	}
	if (split[i] && split[i + 1] && (is_redirections(split[i])))
		return (1);
	return (2);
}
