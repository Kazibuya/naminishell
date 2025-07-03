/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_env_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 06:21:28 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 06:21:28 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/* Init the index pointer: 
 * index 0 = 0;
 * index 1 = 1;
 * index 2 = 0*/
static void	init_index_len(int idx[3])
{
	idx[0] = 0;
	idx[1] = 1;
	idx[2] = 0;
}

/* Either get the length of the expanded variable or simply increment idx[2] */
static void	new_dollar(int idx[3], char *line, char **envp)
{
	if (env_name(line[idx[0]]))
		len_env(line, envp, &(idx[0]), &(idx[2]));
	else if (ft_strlen(line) != (size_t)idx[0]
		&& (line[idx[0] + 1] == '\"' || line[idx[0] + 1] == '\''))
		return ;
	else
		idx[2]++;
}

char	*ft_strndup(char *str, int len)
{
	char	*res;

	res = ft_calloc((len * 2 + 1), 1);
	if (!res)
		return (0);
	res[len] = 0;
	while (len--)
		res[len] = str[len];
	return (res);
}

/* Verif variable meets the standard*/
int	env_name(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	if (c == '_')
		return (1);
	if (c >= 'a' && c <= 'z')
		return (1);
	if (c >= 'A' && c <= 'Z')
		return (1);
	return (0);
}

/* This fonction calcul the len of the line.
 * VALUE RETURN : 
 * -1 ERROR.
 *  Length of the line */
int	len(char *line, char **envp, int *idx)
{
	init_index_len(idx);
	while (line[idx[0]])
	{
		if (line[idx[0]] == '\"' && ++idx[0] && ++idx[2])
			idx[1] = (idx[1] + 1) % 2;
		while (idx[1] != 0 && line[idx[0]] == '\'' && idx[0])
		{
			idx[2] += 2;
			while (line[idx[0]] && line[idx[0]] != '\'' && ++idx[0])
				idx[2]++;
			if (line[idx[0]] == 0)
				return (-1);
			idx[0]++;
		}
		while (line[idx[0]] == '$' && ++idx[0])
			new_dollar(idx, line, envp);
		while (line[idx[0]] && line[idx[0]] != '\"' && (line[idx[0]] != '\''
				|| !idx[1]) && line[idx[0]] != '$' && ++idx[0])
			idx[2]++;
		if (line[idx[0]] && line[idx[0]] != '\"')
			idx[0]++;
	}
	if (idx[1] == 0)
		return (-1);
	return (idx[2]);
}
