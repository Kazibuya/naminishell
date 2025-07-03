/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 01:49:14 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 16:28:53 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static size_t	getpos_u(char *str, char c)
{
	return (ft_strchr(str, c) - str);
}

static int	get_idx_u(char *str, char **env)
{
	size_t	i;

	i = -1;
	while (env[++i])
	{
		if (!ft_strncmp(str, env[i], ft_strlen(str))
			&& getpos_u(env[i], '=') == ft_strlen(str))
			return (i);
		else if (ft_strcmp(str, env[i]))
			return (i);
	}
	return (-1);
}

size_t	count_bytes(char **env, int pos)
{
	size_t	result;
	int		i;

	i = -1;
	result = 0;
	while (++i != pos && env[i])
		result += sizeof(env[i]);
	return (result);
}

char	**unset_env(char **env, size_t pos, size_t i, size_t j)
{
	char	**new_env;
	size_t	len;

	len = 0;
	while (env[len])
		++len;
	new_env = malloc(sizeof(char *) * len);
	if (!new_env)
		return (NULL);
	while (++i < len)
	{
		if (i == pos)
			continue ;
		new_env[j] = ft_strdup(env[i]);
		if (!new_env[j])
		{
			free_tab(&new_env);
			return (NULL);
		}
		++j;
	}
	new_env[j] = NULL;
	free_tab(&env);
	return (new_env);
}

int	unset(t_cmd *command, char ***envp)
{
	int	i;
	int	pos;

	if (!envp[0])
		return (EXIT_FAILURE);
	i = 0;
	while (command->arg[++i])
	{
		pos = get_idx_u(command->arg[i], *envp);
		if (pos != -1)
			*envp = unset_env(*envp, pos, -1, 0);
	}
	return (EXIT_SUCCESS);
}
