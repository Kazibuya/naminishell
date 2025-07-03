/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 06:17:29 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 06:17:29 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	simple_quote(char *first, char *line, char *pos)
{
	char	*last;

	if ((ft_strlen(first) - ft_strlen(line)) == 1)
		return (0);
	if (first)
	{
		last = ft_strchr(first + 1, '\'');
		if (!last && ft_strlen(first) == ft_strlen(line))
			return (1);
		if (!last)
			return (0);
		if (pos > first && pos < last)
			return (0);
	}
	return (-1);
}

int	double_quote(char *first2, char *line, char *pos)
{
	char	*last;

	if ((ft_strlen(first2) - ft_strlen(line)) == 1)
		return (0);
	if (first2)
	{
		last = ft_strchr(first2 + 1, '\"');
		if (!last)
			return (0);
		if (pos > first2 && pos < last)
			return (0);
	}
	return (-1);
}

int	ok_or_not(char *line, char *pos)
{
	char	*first;
	char	*first2;
	int		status;

	first = ft_strchr(line, '\'');
	if (first)
	{
		status = simple_quote(first, line, pos);
		if (status != -1)
			return (status);
	}
	first2 = ft_strchr(line, '\"');
	if (first2)
	{
		status = double_quote(first2, line, pos);
		if (status != -1)
			return (status);
	}
	return (1);
}
