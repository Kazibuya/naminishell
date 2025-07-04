/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_eq_plus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 04:08:08 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 04:08:08 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	var_not_found(t_export *exp, char ***envp)
{
	char	*new;

	new = malloc(exp->len + 1 + ft_strlen(exp->value) + 1);
	if (!new)
		return (EXIT_FAILURE);
	ft_strlcpy(new, exp->var_name, exp->len + 1);
	new[exp->len] = '=';
	ft_strlcpy(new + exp->len + 1, exp->value, ft_strlen(exp->value) + 1);
	*envp = dupp_and_add(*envp, new, -1);
	if (!*envp)
	{
		free(new);
		return (EXIT_FAILURE);
	}
	free(new);
	return (EXIT_SUCCESS);
}

static int	add_to_var(t_export *exp, char ***envp)
{
	exp->old_val = ft_strchr((*envp)[exp->pos], '=');
	if (exp->old_val)
		exp->old_val++;
	exp->new = malloc(exp->len + 1 + ft_strlen(exp->old_val)
			+ ft_strlen(exp->value) + 1);
	if (!exp->new)
	{
		to_free(exp->var_name, exp->value, NULL, NULL);
		return (EXIT_FAILURE);
	}
	ft_strlcpy(exp->new, exp->var_name, exp->len + 1);
	exp->new[exp->len] = '=';
	ft_strlcpy(exp->new + exp->len + 1, exp->old_val,
		ft_strlen(exp->old_val) + 1);
	ft_strlcat(exp->new, exp->value, exp->len + 1
		+ ft_strlen(exp->old_val) + ft_strlen(exp->value) + 1);
	*envp = dupp_and_add(*envp, exp->new, exp->pos);
	if (!*envp)
	{
		to_free(exp->new, exp->var_name, exp->value, NULL);
		return (EXIT_FAILURE);
	}
	free(exp->new);
	return (EXIT_SUCCESS);
}

static int	init_export(t_export *export, char *str, char ***envp)
{
	export->pos = 0;
	export->len = 0;
	export->check = ft_strnstr(str, "+=", ft_strlen(str));
	if (!export->check)
		return (EXIT_FAILURE);
	export->len = export->check - str;
	export->var_name = ft_substr(str, 0, export->len);
	export->new = ft_strjoin(export->var_name, "=");
	if (!export->new)
	{
		to_free(export->var_name, export->check, NULL, NULL);
		return (EXIT_FAILURE);
	}
	export->value = ft_strdup(export->check + 2);
	if (!export->value)
	{
		to_free(export->var_name, export->check, export->new, NULL);
		return (EXIT_FAILURE);
	}
	export->pos = get_idx(export->new, *envp);
	free_string(&export->new);
	return (EXIT_SUCCESS);
}

static int	export_eq_plus(char *str, char ***envp)
{
	t_export	export;

	if (init_export(&export, str, envp))
		return (EXIT_FAILURE);
	if (export.pos == -1)
	{
		if (var_not_found(&export, envp))
		{
			return (EXIT_FAILURE);
		}
	}
	else
	{
		if (add_to_var(&export, envp))
			return (EXIT_FAILURE);
	}
	free(export.var_name);
	free(export.value);
	return (EXIT_SUCCESS);
}

int	err_or_plus_eq(int i, int tmp, t_cmd *command, char ***envp)
{
	if (tmp == 0)
		g_exit = 1;
	else if (command->arg[i][tmp] == '+' && command->arg[i][tmp + 1] == '=')
	{
		if (export_eq_plus(command->arg[i], envp))
			return (EXIT_FAILURE);
		return (EXIT_SUCCESS);
	}
	g_exit = 1;
	err_msg("export: ", command->arg[i], ": not a valid identifier\n");
	return (EXIT_FAILURE);
}
