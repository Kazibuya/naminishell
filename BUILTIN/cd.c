/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 01:53:00 by namichel          #+#    #+#             */
/*   Updated: 2025/05/31 02:24:46 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	cd(t_cmd *command, char ***envp)
{
	char	*home;
	char	*oldpath;
	int		count;

	count = count_tab(command->arg);
	oldpath = getpwd();
	home = 0;
	if (count > 2)
	{
		perror("cd: too many arguments\n");
		free(oldpath);
		return (EXIT_FAILURE);
	}
	if (count == 2)
	{
		if (cd_with_arg(command, envp, oldpath))
			return (EXIT_FAILURE);
	}
	else
	{
		if (cd_no_arg(home, envp, oldpath))
			return (EXIT_FAILURE);
	}
	free(oldpath);
	return (EXIT_SUCCESS);
}
