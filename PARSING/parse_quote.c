/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_quote.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 21:00:58 by lviravon          #+#    #+#             */
/*   Updated: 2025/05/31 00:37:34 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	doubles_quote(int *i, char *str, char **new_str, t_inputs *in)
{
	in->split = 2;
	if (str[i[0]])
		i[0]++;
	if (str[i[0]] == '\"')
	{
		i[0]++;
		return (1);
	}
	while (str[i[0]] && str[i[0]] != '\"')
	{
		if (str[i[0]] == '$' && in->bexpand != 1 && ++i[0])
		{
			dollar(*new_str, str, i, in->envp);
			continue ;
		}
		if (str[i[0]] && str[i[0]] != '\"')
			(*new_str)[i[1]++] = str[i[0]++];
	}
	if (str[i[0]])
		i[0]++;
	return (1);
}

char	*new_str_(char *new_str, t_inputs *in, char *str, int *i)
{
	while (str[i[0]])
	{
		if (str[i[0]] == '$' && str[i[0] + 1] == '\"')
			i[0]++;
		if (str[i[0]] && str[i[0]] == '\"')
		{
			if (doubles_quote(i, str, &new_str, in) == 1)
				continue ;
		}
		if (str[i[0]] == '$' && str[i[0] + 1] == '\'')
			i[0]++;
		if (str[i[0]] && str[i[0]] == '\'')
			if (simple_quotes(i, str, &new_str, in) == 1)
				continue ;
		if (str[i[0]] == '$' && in->bexpand != 1 && ++i[0])
		{
			dollar(new_str, str, i, in->envp);
			if (in->split != 2)
				in->split = 1;
			continue ;
		}
		if (str[i[0]])
			new_str[i[1]++] = str[i[0]++];
	}
	return (new_str);
}

char	*verif_quote(char *str, t_inputs *in)
{
	int		quote;
	int		i[5];
	int		size;
	char	*new_str;
	int		idx[3];

	inits_idx(i);
	if (ft_strlen(str) == 4 && (ft_strcmp(str, "\'\"\"\'")
			|| ft_strcmp(str, "\"\'\'\"")))
		return (str);
	if (ft_strlen(str) == 2 && (ft_strcmp(str, "\"\"")
			|| ft_strcmp(str, "\'\'")))
		return (str);
	quote = count_supr_quote(str);
	size = len(str, in->envp, idx);
	if (size != -1)
		size = size - quote;
	else
		size = quote;
	new_str = ft_calloc(size + 2, 10);
	new_str = new_str_(new_str, in, str, i);
	new_str[i[1]] = '\0';
	free(str);
	return (new_str);
}

static char	**copy_str(char **split, char *tmp, int i, t_inputs *in)
{
	(void)tmp;
	while (split[i])
	{
		split[i] = verif_quote(split[i], in);
		if (!split[i])
			return (0);
		i++;
	}
	return (split);
}

char	**supre_quote(char **split, t_inputs *in)
{
	split = copy_str(split, "", 0, in);
	if (!split)
		return (0);
	return (split);
}
