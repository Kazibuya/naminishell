/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_cmd_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:30:47 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 08:30:47 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_redirections(char *str)
{
	if (ft_strcmp(str, ">") || ft_strcmp(str, ">>") || ft_strcmp(str, "<")
		|| ft_strcmp(str, "<<"))
		return (1);
	return (0);
}

int	pipe_count(t_cmd *cmds)
{
	int		i;
	t_cmd	*tmp;

	i = 0;
	tmp = cmds;
	while (tmp)
	{
		if (fork_needed(tmp) && tmp->in.fd != -1 && tmp->out.fd != -1)
			i++;
		tmp = tmp->next;
	}
	return (i);
}

int	count_tabs(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		i++;
	return (i);
}

char	**init_realloc(char **new_split, char **split)
{
	char	**realloced_split;
	int		size_n;

	size_n = count_tabs(new_split) + count_tabs(split);
	realloced_split = ft_calloc(sizeof(char *) * (size_n + 1), 2);
	return (realloced_split);
}

char	**new_split_(char **split, int i, int index3, int index2)
{
	char	**new_split;
	int		index;
	char	**realloced_split;

	index = 0;
	new_split = token_split(split[i]);
	realloced_split = init_realloc(new_split, split);
	if (!realloced_split)
		return (NULL);
	while (split[index3])
	{
		if (index3 == i)
		{
			index3++;
			while (new_split[index2])
				realloced_split[index++] = ft_strdup(new_split[index2++]);
		}
		if (!split[index3])
			break ;
		else
			realloced_split[index++] = ft_strdup(split[index3++]);
	}
	free_tab(&new_split);
	free_tab(&split);
	return (realloced_split);
}
