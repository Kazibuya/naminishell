/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 04:10:29 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 04:10:29 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	exp_pwd(char ***envp, char *new_pwd)
{
	int	pos;

	pos = get_idx(new_pwd, *envp);
	if (pos != -1)
	{
		*envp = dupp_and_add(*envp, new_pwd, pos);
	}
}

int	getpos(char *str, char c)
{
	int	pos;

	pos = ft_strchr(str, c) - str;
	if (pos == 0)
		return (ft_strlen(str));
	return (pos);
}

void	to_free(char *s1, char *s2, char *s3, char *s4)
{
	free(s1);
	free(s2);
	free(s3);
	free(s4);
}

int	get_idx(char *str, char **env)
{
	size_t	i;

	i = -1;
	while (env[++i])
	{
		if (!ft_strncmp(str, env[i], getpos(str, '=')))
			return (i);
	}
	return (-1);
}
