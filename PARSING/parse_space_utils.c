/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_space_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:15:10 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 08:15:10 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	loop(char *line, int *i, int *n, char c)
{
	int	check;

	check = 0;
	if (*i > 0 && line[*i - 1] != ' ')
		++(*n);
	while (line[*i] && line[*i] == c)
	{
		if (line[*i + 1] == 0)
			return (-1);
		(*i)++;
		(*n)++;
		check++;
		if (check == 3)
			return (-1);
		if (line[*i] && line[*i] != ' ' && line[*i] != c)
			(*n)++;
	}
	return (0);
}

int	count(char *line)
{
	int	i;
	int	n;
	int	quote;

	quote = 0;
	i = 0;
	n = 0;
	while (line[i])
	{
		if (line[i] == '\"' && quote != 2)
			quote = (quote + 1) % 2;
		if (line[i] == '\'' && quote != 1)
			quote = (quote + 2) % 4;
		if (line[i] == '<' && quote == 0)
			if (loop(line, &i, &n, '<'))
				return (-1);
		if (line[i] == '>' && quote == 0)
			if (loop(line, &i, &n, '>'))
				return (-1);
		i++;
		n++;
	}
	return (n);
}

int	proxy(char *sign)
{
	if (*(sign) != '\'' && *(sign + 2) != '\'')
		if (*(sign) != '\"' && *(sign + 2) != '\"')
			return (1);
	return (0);
}

void	putstr(char *res, char *line, int i, int x)
{
	char	*tmp;
	char	*tmp_tmp;

	tmp = ft_strdup(line);
	tmp_tmp = tmp;
	while (line[++i])
	{
		res[i + x] = line[i];
		if (ok_or_not(tmp, &line[i]) == 1)
		{
			if (line[i] != '>' && line[i] != '<' && line[i] != ' ' && line[i
					+ 1] && line[i + 2] && (line[i + 1] == '>' || line[i
						+ 1] == '<') && proxy(&line[i]))
				res[i + ++x] = ' ';
			if (line[i] == '<' && line[i + 1] && line[i + 1] != '<' && line[i
					+ 1] != ' ')
				res[i + ++x] = ' ';
			if (line[i] == '>' && line[i + 1] && line[i + 1] != '>' && line[i
					+ 1] != '\'')
				res[i + ++x] = ' ';
		}
		if (tmp)
			tmp++;
	}
	free_string(&tmp_tmp);
}

int	char_redirections(char c)
{
	if (c == '>' || c == '<')
		return (1);
	return (0);
}
