/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   duplicate_env.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 06:02:27 by namichel          #+#    #+#             */
/*   Updated: 2025/05/30 23:58:32 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**dup_env(char **envp)
{
	int		i;
	char	**result;

	i = 0;
	while (envp[i])
		i++;
	if (i == 0)
	{
		result = malloc(sizeof(char *) * 2);
		if (!result)
			return (NULL);
		result[0] = ft_strjoin("PWD=", getpwd());
		i++;
	}
	else
	{
		result = malloc(sizeof(char *) * (i + 1));
		if (!result)
			return (NULL);
		i = -1;
		while (envp[++i])
			result[i] = ft_strdup(envp[i]);
	}
	result[i] = NULL;
	return (result);
}
