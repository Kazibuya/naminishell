/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:43:41 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 08:43:41 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_helper(char *line, int *i)
{
	while (line[*i] && line[*i] == '\'' && line[++(*i)])
	{
		while (line[*i] != '\'')
		{
			if (line[*i] == '\0')
				return (-1);
			(*i)++;
		}
		(*i)++;
	}
	while (line[*i] && line[*i] == '\"' && line[++(*i)])
	{
		while (line[*i] != '\"')
		{
			if (line[*i] == '\0')
				return (-1);
			(*i)++;
		}
		(*i)++;
	}
	while (line[*i] && (line[*i] != ' ' && (line[*i] < 9 || line[*i] > 13))
		&& line[*i] != '\'' && line[*i] != '\"')
		(*i)++;
	return (0);
}

int	ft_strcmp(char *s1, char *s2)
{
	if (s1 == 0 || s2 == 0)
		return (-1);
	while (*s1 && *s2 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	if (*s1 == 0 && *s2 == 0)
		return (1);
	return (0);
}
