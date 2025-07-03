/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_failure.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 02:05:43 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 02:05:43 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	err_msg(char *s1, char *s2, char *s3)
{
	ft_putstr_fd(s1, 2);
	ft_putstr_fd(s2, 2);
	ft_putstr_fd(s3, 2);
}

int	failure(char *arg)
{
	struct stat	st;

	if (!strchr(arg, '/'))
	{
		err_msg("minishell: ", arg, ": command not found\n");
		return (127);
	}
	if (stat(arg, &st) == -1)
	{
		err_msg("minishell: ", arg, ": No such file or directory\n");
		return (127);
	}
	if (S_ISDIR(st.st_mode))
	{
		err_msg("minishell: ", arg, ": Is a directory\n");
		return (126);
	}
	if (access(arg, X_OK) == -1)
	{
		err_msg("minishell: ", arg, ": Permission denied\n");
		return (126);
	}
	return (0);
}
