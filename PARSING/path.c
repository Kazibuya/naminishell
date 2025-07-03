/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:27:09 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 08:27:09 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*expend_equal(char *s)
{
	size_t	len;
	char	*add_eq;

	len = ft_strlen(s);
	add_eq = malloc(len + 2);
	if (!add_eq)
		return (0);
	ft_memcpy(add_eq, s, len);
	add_eq[len] = '=';
	add_eq[len + 1] = 0;
	return (add_eq);
}

char	*my_getenv(char *s, char **envp)
{
	char	*new_str;
	int		i;
	int		j;

	new_str = NULL;
	i = 0;
	new_str = expend_equal(s);
	if (!new_str)
		return (0);
	while (envp[i])
	{
		if (ft_strncmp(new_str, envp[i], ft_strlen(new_str)) == 0)
			break ;
		i++;
	}
	if (envp[i] == 0)
	{
		free(new_str);
		return (0);
	}
	j = 0;
	while (s[j])
		j++;
	free(new_str);
	return (&(envp[i][j + 1]));
}

char	*path_conca(char *s1, char *s2)
{
	char	*result;
	int		len;
	int		i;

	len = 0;
	while (s1[len])
		len++;
	i = 0;
	while (s2[i])
		i++;
	len += i + 1;
	result = malloc(len + 1);
	if (result == 0)
		return (0);
	result[0] = 0;
	len = 0;
	i = 0;
	while (s1[i])
		result[len++] = s1[i++];
	result[len++] = '/';
	i = 0;
	while (s2[i])
		result[len++] = s2[i++];
	result[len] = '\0';
	return (result);
}

void	path(t_cmd *cmd, char **envp)
{
	int		i;
	char	*path_cmd;
	char	*path;
	char	**all;

	path = my_getenv("PATH", envp);
	if (path == 0)
		return ;
	all = ft_split(path, ':');
	if (all == 0)
		return ;
	i = 0;
	while (all[i])
	{
		path_cmd = path_conca(all[i++], cmd->cmd);
		if (access(path_cmd, X_OK) == 0)
		{
			free_string(&cmd->cmd);
			cmd->cmd = path_cmd;
			break ;
		}
		free_string(&path_cmd);
	}
	free_tab(&all);
}
