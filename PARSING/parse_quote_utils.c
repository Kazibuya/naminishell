/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_quote_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 07:54:13 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 07:54:13 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	*inits_idx(int *i)
{
	i[0] = 0;
	i[1] = 0;
	i[2] = 0;
	i[3] = 1;
	i[4] = 0;
	return (i);
}

int	count_double_quote(char *str, int *i, int supr)
{
	supr++;
	if (str[*i])
		(*i)++;
	while (str[*i] != '\"')
	{
		if (!str[*i])
			return (supr);
		(*i)++;
	}
	supr++;
	return (supr);
}

int	count_single_quote(char *str, int *i, int supr)
{
	supr++;
	if (str[*i])
		(*i)++;
	while (str[*i] != '\'')
	{
		if (!str[*i])
			return (supr);
		(*i)++;
	}
	supr++;
	return (supr);
}

int	count_supr_quote(char *str)
{
	int	i;
	int	supr;

	i = 0;
	supr = 0;
	while (str[i])
	{
		if (str[i] == '\"')
			supr = count_double_quote(str, &i, supr);
		if (str[i] == '\'')
			supr = count_single_quote(str, &i, supr);
		if (str[i])
			i++;
	}
	return (supr);
}

int	simple_quotes(int *i, char *str, char **new_str, t_inputs *in)
{
	in->split = 2;
	if (str[i[0]])
		i[0]++;
	if (str[i[0]] == '\'')
	{
		i[0]++;
		return (1);
	}
	while (str[i[0]] && str[i[0]] != '\'')
		(*new_str)[i[1]++] = str[i[0]++];
	if (str[i[0]])
		i[0]++;
	return (1);
}
