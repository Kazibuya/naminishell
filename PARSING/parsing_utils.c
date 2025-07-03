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

char	*parsing_line(char *line)
{
	if (line[0] == 0)
		return (0);
	line = cut_space(line, -1, -1);
	if (line)
		line = exitval(line);
	if (line)
		line = space(line);
	if (line)
	{
		if (line[0] == '|' || line[0] == '\n')
		{
			free_string(&line);
			return (0);
		}
	}
	if (!line)
		return (0);
	return (line);
}
