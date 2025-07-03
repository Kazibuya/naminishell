/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 06:04:36 by namichel          #+#    #+#             */
/*   Updated: 2025/05/27 18:41:02 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*getpwd(void)
{
	char			*pwd;

	pwd = getcwd(NULL, 0);
	return (pwd);
}

int	pwd(char **envp)
{
	char	*pwd;
	char	*new;

	pwd = getpwd();
	if (!pwd)
	{
		new = my_getenv("PWD", envp);
		printf("%s\n", new);
	}
	if (pwd)
		printf("%s\n", pwd);
	if (pwd)
		free(pwd);
	return (0);
}
