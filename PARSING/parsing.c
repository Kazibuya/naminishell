/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 06:36:28 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 19:52:16 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	search(char *s, char c)
{
	while (*s)
	{
		if (*s == c)
			return (1);
		s++;
	}
	return (0);
}

char	**tab_syntax(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		if (ft_strcmp(tab[0], "|"))
		{
			free_tab(&tab);
			return (NULL);
		}
		if ((is_redirections(tab[i]) || ft_strcmp(tab[i], "|"))
			&& ft_strcmp(tab[i + 1], "|"))
		{
			free_tab(&tab);
			return (NULL);
		}
		i++;
	}
	if (is_redirections(tab[i - 1]) || ft_strcmp(tab[i - 1], "|"))
	{
		free_tab(&tab);
		return (NULL);
	}
	return (tab);
}

char	**skip_voidarg(char **split)
{
	int		i;
	int		j;
	char	**res;

	j = 0;
	i = 0;
	res = ft_calloc(sizeof(char *) * (count_line(split)), 2);
	while (split[i])
	{
		if (ft_strcmp(split[i], ""))
		{
			i++;
			continue ;
		}
		res[j] = ft_strdup(split[i]);
		j++;
		i++;
	}
	free_tab(&split);
	return (res);
}

static char	**parsing_split(char *line, char **split, t_inputs *inputs)
{
	int	i;

	inputs->bexpand = 0;
	i = 0;
	while (split[i])
	{
		if (ft_strcmp(split[i], "<<"))
		{
			i++;
			if (search(line, '\'') || search(line, '\"'))
				inputs->bexpand = 1;
		}
		if (split[i])
			i++;
	}
	return (split);
}

char	*parsing(t_inputs *inputs, char *line, char **envp)
{
	char	**split;

	inputs->envp = envp;
	inputs->split = 0;
	line = parsing_line(line);
	if (!line)
		return (0);
	split = token_split(line);
	if (split)
		split = parsing_split(line, split, inputs);
	if (split)
		split = tab_syntax(split);
	if (split)
		split = skip_voidarg(split);
	if (split)
		set_cmd(inputs, split, 0, 0);
	if (!inputs->cmds)
	{
		free_string(&line);
		free_tab(&split);
	}
	if (!split)
		free_string(&line);
	return (line);
}
