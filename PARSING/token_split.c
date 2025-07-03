/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 07:20:21 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 18:09:34 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	init_token(t_token *t)
{
	t->len = 0;
	t->td = 0;
	t->tmp = 0;
	t->type = 0;
}

static char	*cpy_str(char *s, t_token *t, int *i)
{
	char	*res;
	int		next;

	res = malloc(t->len - t->td + 1);
	if (!res)
		return (0);
	res[t->len - t->td] = 0;
	next = 0;
	while (t->len-- - t->td)
	{
		if (s[*i + t->len - next] == '\"' && (t->type == 0 || t->type == 2))
			t->type = (t->type + 2) % 4;
		if (s[*i + t->len - next] == '\'' && (t->type == 0 || t->type == 1))
			t->type = (t->type + 1) % 2;
		res[t->len - t->td] = s[*i + t->len - next];
	}
	return (res);
}

static char	*split_str(char *s, int *i)
{
	t_token	t;
	char	*res;

	if (!s)
		return (0);
	init_token(&t);
	while (s[*i + t.len] && ((s[*i + t.len] != ' ' && (s[*i + t.len] < 9
					|| s[*i + t.len] > 13)) || t.type))
	{
		if (s[*i + t.len] == '\"' && (t.type == 0 || t.type == 2))
			t.type = (t.type + 2) % 4;
		if (s[*i + t.len] == '\'' && (t.type == 0 || t.type == 1))
			t.type = (t.type + 1) % 2;
		t.len++;
	}
	t.tmp = t.len;
	res = cpy_str(s, &t, i);
	*i += t.tmp;
	return (res);
}

static int	count_token(char *line)
{
	int	i;
	int	arg;

	i = 0;
	arg = 0;
	while (line[i])
	{
		if (line[i] == ' ' || (line[i] >= 9 && line[i] <= 13))
		{
			while (line[i] == ' ' || (line[i] >= 9 && line[i] <= 13))
				i++;
			if (line[i] == 0 && arg == 0)
				return (-1);
			if (line[i] == 0)
				return (arg);
		}
		if (count_helper(line, &i) == -1)
			return (-1);
		if (line[i] == '\'' || line[i] == '\"')
			arg--;
		arg++;
	}
	return (arg);
}

char	**token_split(char *line)
{
	char	**res;
	int		arg;
	int		i;
	int		tmp;

	arg = count_token(line);
	if (arg == -1)
		return (0);
	res = malloc(sizeof(char *) * (arg + 1));
	if (!res)
		return (0);
	res[arg] = 0;
	i = 0;
	tmp = arg;
	arg = 0;
	while (arg < tmp)
	{
		while (line[i] == ' ' || (line[i] >= 9 && line[i] <= 13))
			i++;
		res[arg] = split_str(line, &i);
		arg++;
	}
	return (res);
}
