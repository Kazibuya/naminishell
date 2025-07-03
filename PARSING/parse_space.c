/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_space.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 05:00:31 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 19:01:18 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static	void	splitted_redirec_single(char *str, int *i, int *y, char **res)
{
	(*res)[(*y)++] = str[(*i)++];
	while (str[(*i)] && str[(*i)] != '\'')
		(*res)[(*y)++] = str[(*i)++];
	(*res)[(*y)++] = str[(*i)++];
}

static	void	splitted_redirec_double(char *str, int *i, int *y, char **res)
{
	(*res)[(*y)++] = str[(*i)++];
	while (str[(*i)] && str[(*i)] != '\"')
		(*res)[(*y)++] = str[(*i)++];
	(*res)[(*y)++] = str[(*i)++];
}

static char	*result_of_res(char *str, int i, int y, char *res)
{
	while (str[i])
	{
		if (str[i] == '\'')
		{
			splitted_redirec_single(str, &i, &y, &res);
			continue ;
		}
		if (str[i] == '\"')
		{
			splitted_redirec_double(str, &i, &y, &res);
			continue ;
		}
		if (i != 0 && char_redirections(str[i]) && str[i + 1]
			&& !char_redirections(str[i + 1]) && !char_redirections(str[i - 1]))
		{
			res[y++] = ' ';
			res[y++] = str[i++];
			continue ;
		}
		res[y++] = str[i++];
	}
	return (res);
}

char	*split_on_redirection(char *str)
{
	int		i;
	int		y;
	char	*res;

	y = 0;
	i = 0;
	res = ft_calloc(sizeof(char) * ft_strlen(str) * 2, 1);
	if (!res)
		return (NULL);
	res = result_of_res(str, i, y, res);
	free_string(&str);
	return (res);
}

char	*space(char *line)
{
	int		n;
	char	*res;

	n = count(line);
	if (n == -1)
	{
		free(line);
		return (NULL);
	}
	res = ft_calloc(sizeof(char) * (n * 2 + 1), 1);
	if (!res)
	{
		free(line);
		return (0);
	}
	res[n] = '\0';
	putstr(res, line, -1, 0);
	res = split_on_redirection(res);
	free(line);
	return (res);
}
