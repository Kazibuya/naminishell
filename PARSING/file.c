/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lviravon <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 08:36:24 by lviravon          #+#    #+#             */
/*   Updated: 2025/06/21 08:36:24 by lviravon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	setup_infile(char **split, int *i, t_inputs *bexpand, t_cmd *inputs)
{
	++(*i);
	if (inputs->in.file)
		free_string(&(inputs->in.file));
	inputs->in.file = verif_quote(ft_strdup(split[(*i)++]), bexpand);
	inputs->in.flag = O_RDONLY;
	inputs->in.fd = open(inputs->in.file, inputs->in.flag);
	close(inputs->in.fd);
}

int	setup_heredoc(char **split, int *i, t_inputs *bexpand, t_cmd *inputs)
{
	char	*tmp;

	++(*i);
	if (g_exit == 130)
		g_exit += 1;
	inputs->in.eof = verif_quote(ft_strdup(split[(*i)++]), bexpand);
	tmp = heredoc(inputs->in.eof, bexpand);
	if (!bexpand->cmds)
	{
		free(tmp);
		return (-1);
	}
	inputs->in.file = tmp;
	inputs->in.flag = O_RDONLY;
	inputs->in.fd = open(inputs->in.file, inputs->in.flag);
	close(inputs->in.fd);
	return (1);
}

void	setup_outfile(char **split, int *i, t_inputs *bexpand, t_cmd *inputs)
{
	++(*i);
	if (inputs->out.file)
		free_string(&(inputs->out.file));
	inputs->out.file = verif_quote(ft_strdup(split[(*i)++]), bexpand);
	inputs->out.flag = O_CREAT | O_WRONLY | O_TRUNC;
	inputs->out.fd = open(inputs->out.file, inputs->out.flag, 0644);
	close(inputs->out.fd);
}

void	setup_append(char **split, int *i, t_inputs *bexpand, t_cmd *inputs)
{
	++(*i);
	if (inputs->out.file)
		free_string(&(inputs->out.file));
	inputs->out.file = verif_quote(ft_strdup(split[(*i)++]), bexpand);
	inputs->out.flag = O_CREAT | O_APPEND | O_WRONLY;
	inputs->out.fd = open(inputs->out.file, inputs->out.flag, 0644);
	close(inputs->out.fd);
}

int	fill_infos(char **split, t_cmd *inputs, int *i, t_inputs *bexpand)
{
	if (inputs->in.fd == -1 || inputs->out.fd == -1)
	{
		(*i)++;
		(*i)++;
		return (1);
	}
	if (split[*i] && ft_strcmp("<", split[*i]))
		setup_infile(split, i, bexpand, inputs);
	else if (split[*i] && ft_strcmp("<<", split[*i]))
	{
		if (!setup_heredoc(split, i, bexpand, inputs))
			return (-1);
	}
	else if (split[*i] && split[*i + 1] && ft_strcmp(">", split[*i]))
		setup_outfile(split, i, bexpand, inputs);
	else if (split[*i] && ft_strcmp(">>", split[*i]))
		setup_append(split, i, bexpand, inputs);
	else
		return (0);
	return (1);
}
