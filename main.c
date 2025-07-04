/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 23:44:56 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 18:58:08 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int		g_exit = 0;

void	init_inputs(t_inputs *inputs)
{
	inputs->loop_status = 1;
	inputs->cmds = NULL;
}

static int	is_all_spaces(char *terminal)
{
	int	i;

	i = 0;
	while (terminal[i] == ' ' || (terminal[i] >= 9 && terminal[i] <= 13))
		i++;
	if (terminal[i] == '\0')
	{
		g_exit = 0;
		return (1);
	}
	i = 0;
	return (0);
}

static int	gestion_loop(char *terminal, t_inputs *inputs, char ***envp)
{
	if (terminal == 0)
	{
		rl_clear_history();
		ft_putstr_fd("exit\n", 2);
		inputs->loop_status = 0;
		return (1);
	}
	if (terminal && *terminal != '\0')
		add_history(terminal);
	if (is_all_spaces(terminal))
	{
		free_string(&terminal);
		return (2);
	}
	if (terminal)
		terminal = parsing(inputs, terminal, *envp);
	if (terminal != NULL)
	{
		free_string(&terminal);
		exec_cmd(inputs, envp);
		free_inputs(inputs);
		return (-1);
	}
	return (0);
}

void	minishell_loop(char ***envp)
{
	char		*terminal;
	t_inputs	inputs;
	int			status;

	init_inputs(&inputs);
	while (inputs.loop_status)
	{
		terminal = readline(MAGENTA"Naminishell$>"RESET);
		status = gestion_loop(terminal, &inputs, envp);
		if (status == 1)
			break ;
		else if (status == 2)
			continue ;
		else if (status == -1)
			continue ;
		else if (g_exit == 130 && inputs.loop_status == 2)
			inputs.loop_status = 1;
		else
			g_exit = 2;
	}
	rl_clear_history();
}

int	main(int argc, char **argv, char **envp)
{
	struct termios	old;
	struct termios	new;

	(void)argc;
	(void)argv;
	tcgetattr(STDIN_FILENO, &old);
	new = old;
	new.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &new);
	signal(SIGINT, sig_int);
	signal(SIGQUIT, SIG_IGN);
	envp = dup_env(envp);
	if (envp)
		minishell_loop(&envp);
	tcsetattr(STDIN_FILENO, 0, &old);
	free_tab(&envp);
	return (g_exit);
}
