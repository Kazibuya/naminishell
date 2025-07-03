/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 01:51:05 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 01:51:05 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		i++;
	return (i);
}

void	refresh_env(char ***env, char *oldpath)
{
	char	*pwd;
	char	*newpwd;
	char	*oldpwd;

	pwd = getpwd();
	newpwd = ft_strjoin("PWD=", pwd);
	free(pwd);
	exp_pwd(env, newpwd);
	free(newpwd);
	oldpwd = ft_strjoin("OLDPWD=", oldpath);
	exp_pwd(env, oldpwd);
	free(oldpwd);
}

char	**add_oldpath(char **envp, char *old)
{
	char	**result;

	result = malloc(sizeof(char *) * 3);
	if (!result)
		return (NULL);
	result[0] = ft_strdup(envp[0]);
	result[1] = ft_strjoin("OLDPWD=", old);
	result[2] = NULL;
	return (result);
}

int	cd_with_arg(t_cmd *command, char ***envp, char *oldpath)
{
	if (count_tab(*envp) == 1)
	{
		*envp = add_oldpath(*envp, oldpath);
		if (!*envp)
		{
			free(oldpath);
			return (1);
		}
	}
	if (chdir(command->arg[1]) != -1)
		refresh_env(envp, oldpath);
	else
	{
		perror("cd");
		free(oldpath);
		return (1);
	}
	return (0);
}

int	cd_no_arg(char *home, char ***envp, char *oldpath)
{
	if (count_tab(*envp) == 1 || count_tab(*envp) == 2)
	{
		ft_putstr_fd("cd: HOME not set\n", 2);
		free(oldpath);
		return (1);
	}
	home = my_getenv("HOME", *envp);
	if (chdir(home) == 0)
		refresh_env(envp, oldpath);
	else
		perror("cd");
	return (0);
}
