/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namichel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 23:13:50 by namichel          #+#    #+#             */
/*   Updated: 2025/06/04 19:17:45 by namichel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H


# include "libft/libft.h"
# include "limits.h"
# include <asm-generic/errno-base.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <termio.h>
# include <termios.h>
# include <unistd.h>
// Reset
# define RESET "\033[0m"

// Text colors (classiques)
# define RED "\033[31m"
# define GREEN "\033[32m"
# define YELLOW "\033[33m"
# define BLUE "\033[34m"
# define MAGENTA "\033[35m"
# define CYAN "\033[36m"
# define WHITE "\033[37m"

extern int			g_exit;

typedef struct s_token
{
	int				len;
	int				type;
	int				td;
	int				tmp;
}					t_token;

typedef struct s_file
{
	char			*eof;
	char			*file;
	int				flag;
	int				fd;
}					t_file;

typedef struct s_cmd
{
	t_file			in;
	t_file			out;
	char			*cmd;
	char			**arg;
	struct s_cmd	*next;
}					t_cmd;

typedef struct s_inputs
{
	int				bexpand;
	int				split;
	int				size_pipe;
	char			**envp;
	t_cmd			*cmds;
	int				loop_status;
}					t_inputs;

typedef struct s_exec
{
	pid_t			child;
	pid_t			*pids;
	int				tmp_exit;
	int				size;
	int				pids_count;
	int				prev_pipe_read;
	int				pipe_fd[2];
	int				stdin_cpy;
	int				stdout_cpy;
	int				devnull;
	bool			has_next;
	bool			need_fork;
}					t_exec;

typedef struct s_export
{
	char			*var_name;
	char			*value;
	char			*new;
	char			*old_val;
	char			*check;
	int				pos;
	int				len;
}					t_export;

// PARSING
char				**concatanate(char **args, char *new);
int					not_buitin(char *str);
void				cmd_dup(char **split, char **envp, int *i, t_cmd *ptr);
void				dup_quote(char **split, int i);
int					push_cmd(int i, char **split, t_inputs *inputs,
						t_cmd **ptr);
void				setup_infile(char **split, int *i, t_inputs *bexpand,
						t_cmd *inputs);
int					setup_heredoc(char **split, int *i, t_inputs *bexpand,
						t_cmd *inputs);
void				setup_outfile(char **split, int *i, t_inputs *bexpand,
						t_cmd *inputs);
void				setup_append(char **split, int *i, t_inputs *bexpand,
						t_cmd *inputs);
int					fill_infos(char **split, t_cmd *inputs, int *i,
						t_inputs *bexpand);
int					prep_arg(char ***split, int *i, t_inputs *inputs);
int					finalize_argument(char **split, int *i, char **envp,
						t_cmd *ptr);
int					handle_pipes(char **split, int *i, t_inputs *inputs,
						t_cmd **ptr);
int					handle_arguments(char ***split, int *i, t_inputs *inputs,
						t_cmd *ptr);
int					handle_redirections(char **split, t_cmd *ptr, int *i,
						t_inputs *inputs);
int					open_minishedd_heredoc(char **file);
char				*heredoc(char *eof, t_inputs *bexpand);
int					heredoc_cmp(char *s1, char *s2);
void				print(char *line, int fd);
void				sig_inheredoc(int n);
int					temp_not_or_ok(char *line, char *pos);
char				*cut_space(char *line, int i, int pos);
int					simple_quote(char *first, char *line, char *pos);
int					double_quote(char *first2, char *line, char *pos);
int					ok_or_not(char *line, char *pos);
char				*len_env(char *line, char **envp, int *i, int *len);
void				dollar(char *res, char *line, int idx[5], char **envp);
char				*expand(char *line, char **envp);
char				*ft_strndup(char *str, int len);
int					env_name(char c);
int					len(char *line, char **envp, int *idx);
char				*exitval(char *line);
int					doubles_quote(int *i, char *str, char **new_str,
						t_inputs *in);
char				*new_str_(char *new_str, t_inputs *in, char *str, int *i);
char				*verif_quote(char *str, t_inputs *in);
char				**supre_quote(char **split, t_inputs *in);
int					*inits_idx(int *i);
int					count_double_quote(char *str, int *i, int supr);
int					count_single_quote(char *str, int *i, int supr);
int					count_supr_quote(char *str);
int					simple_quotes(int *i, char *str, char **new_str,
						t_inputs *in);
char				*split_on_redirection(char *str);
char				*space(char *line);
int					loop(char *line, int *i, int *n, char c);
int					count(char *line);
int					proxy(char *sign);
void				putstr(char *res, char *line, int i, int x);
int					char_redirections(char c);
char				**tab_syntax(char **tab);
char				**skip_voidarg(char **split);
char				*parsing(t_inputs *inputs, char *line, char **envp);
char				*parsing_line(char *line);
char				*expend_equal(char *s);
char				*my_getenv(char *s, char **envp);
char				*path_conca(char *s1, char *s2);
void				path(t_cmd *cmd, char **envp);
t_cmd				*new_cmd(void);
int					next_cmd(t_cmd **ptr);
t_cmd				*init_cmd(t_inputs *inputs);
void				end_cmd_settings(char **split, t_inputs *inputs);
int					set_cmd(t_inputs *inputs, char **split, int ret, int i);
int					is_redirections(char *str);
int					pipe_count(t_cmd *cmds);
int					count_tabs(char **tab);
char				**init_realloc(char **new_split, char **split);
char				**new_split_(char **split, int i, int index3, int index2);
char				**token_split(char *line);
int					count_helper(char *line, int *i);
int					ft_strcmp(char *s1, char *s2);

// EXEC
int					exec_builtin(t_cmd *command, char ***envp,
						t_inputs *inputs);
int					is_builtin(t_cmd *command);
void				exec_out_fork(t_cmd *command, char ***envp,
						t_inputs *inputs, int *t_ex);
void				exec_in_fork(t_cmd *command, char ***envp,
						t_inputs *inputs);
int					fork_needed(t_cmd *command);
int					open_redirections(t_cmd *cmd);
void				process_exec(t_inputs *inputs, char ***envp, t_cmd *cmd,
						t_exec *exec);
void				exec_cmd(t_inputs *inputs, char ***envp);
void				err_msg(char *s1, char *s2, char *s3);
int					failure(char *arg);
int					process_redirections(t_cmd *cmd, t_exec *exec);
void				process_child(t_cmd *cmd, t_exec *exec, t_inputs *inputs,
						char ***envp);
void				process_in_parent(t_cmd *cmd, t_exec *exec);
void				process_out_of_fork(t_cmd *cmd, t_exec *exec, t_inputs *in,
						char ***envp);
int					process_in_fork(t_cmd *cmd, t_exec *exec, t_inputs *inputs,
						char ***envp);
int					process_pipe(t_exec *exec);
void				apply_redirections(t_cmd *cmd);
void				close_all_fds(int prev_pipe_read, int pipe_fd[2]);
void				wait_all(pid_t *pids, int count, int tmp_exit);
void				setup_exec(t_exec *exec, int size);
void				close_exec(t_exec *exec);

// GLOBAL
char				**dup_env(char **envp);
void				free_string(char **str);
void				free_cmds(t_cmd *command);
void				free_inputs(t_inputs *inputs);
void				free_tab(char ***tab);
void				sig_int_fork(int n);
void				sig_int(int n);
void				sig_quit(int n);

// BUILTIN
int					cd(t_cmd *command, char ***envp);
int					count_tab(char **tab);
void				refresh_env(char ***env, char *oldpath);
char				**add_oldpath(char **envp, char *old);
int					cd_with_arg(t_cmd *command, char ***envp, char *oldpath);
int					cd_no_arg(char *home, char ***envp, char *oldpath);
void				echo_cmd(char **command);
void				check_echo_arg(t_cmd *cmd, int i, int y);
int					echo(t_cmd *command);
int					env(char **envp);
unsigned long long	ft_atoull(const char *nptr, int i, long long result,
						int neg);
int					b_exit(t_cmd *cmd, t_inputs *inputs);
int					verif_exit(t_cmd *cmd, t_inputs *inputs);
char				**dupp_and_add(char **env, char *add, int pos);
int					export(t_cmd *command, char ***envp, int i, int tmp);
int					err_or_plus_eq(int i, int tmp, t_cmd *command,
						char ***envp);
int					count_line(char **envp);
void				ft_swap(char **a, char **b);
int					cmp(char *s1, char *s2);
char				**sort(char **table);
int					export_nothing(char **envp);
void				exp_pwd(char ***envp, char *new_pwd);
int					getpos(char *str, char c);
void				to_free(char *s1, char *s2, char *s3, char *s4);
int					get_idx(char *str, char **env);
char				*getpwd(void);
int					pwd(char **envp);
size_t				count_bytes(char **env, int pos);
char				**unset_env(char **env, size_t pos, size_t i, size_t j);
int					unset(t_cmd *command, char ***envp);

#endif
