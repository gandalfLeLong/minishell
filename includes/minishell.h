/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 09:30:49 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 13:12:39 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../libft/includes/libft.h"
# include <readline/readline.h>
# include <readline/history.h>
# include <errno.h>
# include <signal.h>

# define PROMPT "\033[0;33mTout_petit_shell$ \033[0m"
# define ERR_INIT_EXEC "Error: Crash init_exec\n"
# define ERR_INIT_PIPES "Error: Crash init_pipes\n"
# define ERR_INIT_CMD "Error: Crash init_commands\n"
# define ERR_FORK "Error: Crash forking processes\n"
# define ERR_CHILD "Error: Crash during child process\n"
# define ERR_BUILTIN "Error: Crash during builtin process\n"
# define ERR_HERE_DOC "Error: Crash during here_doc initialisation\n"
# define PATH_HERE_DOC "/tmp/minishell_here_doc"
# define PID_BUILTIN -256
# define ERR_CMD_UNFOUND "minishell: %s: Command not found\n"
# define ERR_NO_FILE "minishell: %s: No such file or directory\n"

# define SHELLVL "SHLVL=1"
# define UNDER "_=/usr/bin/env"
# define OLD "OLDPWD"
# define RETURN "?=0"

typedef struct s_data	t_data;
typedef struct s_cmd	t_cmd;
typedef struct s_env	t_env;
typedef struct s_lexer	t_lexer;
typedef struct s_redir	t_redir;
typedef struct s_exec	t_exec;
typedef enum e_token	t_token;

enum e_token
{
	PIPE = 1,
	GREAT,
	GREAT_GREAT,
	LESS_LESS,
	LESS,
};

struct s_exec
{
	int		nb_cmd;
	int		infile;
	int		outfile;
	int		index;
	int		builtin;
	int		last_ret_builtin;
	int		*here_docs;
	int		**pipes;
	char	*cmd_line;
	char	**all_lines;
	char	**cmd_args;
	char	**env;
	char	**all_paths;
	char	**all_docs;
	pid_t	*pids_list;
	t_cmd	*cmd_lst;
	t_data	*data;
};

struct s_redir
{
	int		i;
	t_token	token;
	char	*file_path;
	t_redir	*next;
	t_redir	*prev;
};

struct s_cmd
{
	char	*str;
	int		id_lexer_cmd;
	char	**arg;
	int		here_doc;
	int		nb_redir;
	t_redir	*redir;
	t_cmd	*next;
	t_cmd	*prev;
};

struct s_lexer
{
	int		i;
	char	*str;
	t_token	token;
	t_lexer	*next;
	t_lexer	*prev;
};

struct s_env
{
	char	*name;
	char	*value;
	int		old;
	int		current_env;
	int		i;
	t_env	*next;
	t_env	*prev;
};

struct	s_data
{
	t_cmd	*cmd;
	char	*str;
	int		nb_cmd;
	t_env	*env;
	t_lexer	*lexer;
	t_exec	*exec_data;
};

void	add_return_value(t_env *env, int i);
int		check_return(t_env *env);

/*--------------sources/env-------------*/
void	init_env(t_env **env, char **envp, int i);
t_env	*new_env_node(char *str);
char	**split(char *str);
void	whithout_env(t_env **env);

/*--------------sources/lexer------------*/
int		init_lexer(t_lexer **lexer, char *str, t_data *data);
int		check_valid_cmd(char *str);
int		check_lexer(t_lexer **lexer);
int		skip_space(char *str, int ind);
int		verif_quote(char *str);
int		verif_lexer(t_lexer *lexer);

/*--------------sources/free-------------*/
void	free_env(t_data *data);
void	free_lexer(t_lexer **lexer);

/*--------------sources/parser-----------*/
t_lexer	*cross_lexer_node(t_lexer *lexer);
t_redir	*get_redir(t_lexer *lexer, int nb_redir);
t_token	get_redir_token(t_lexer *lexer, int i);
char	**get_arg_second(t_lexer *current, t_cmd *cmd, char **res, int i);
char	*get_redir_file(t_lexer *lexer, int i);
void	*init_redir_node(t_redir **redir);
void	init_parser(t_data *data, t_cmd **cmd, t_lexer *lexer);
void	config_redir(t_lexer *lexer, t_redir **redir);
void	reorg_lexer(t_data *data);
int		count_pipe(t_lexer *lexer);
int		check_nb_redir(t_lexer *lexer);
int		get_nb_arg(t_lexer *lexer, t_cmd *cmd);

/*--------------sources/expander--------*/
char	*remove_quote(char *str);
char	*get_expand_value(char *str, int i, int j, t_env *env);
void	init_expand(t_lexer **lexer, t_data *data);
void	expand_dol(char *str, t_lexer *current, t_env *env);
void	quote_with_dol(char *str, t_lexer *current, t_env *env);
int		is_quote(char c);
int		is_space(char c);
int		is_symb(char c);
int		get_expand_len(char *str, t_env *env);
int		get_res_len(char *str, t_env *env);
int		concat_chain_2(char *dst, char *src);

/*------------sources/print_list--------
void	print_list_lexer(t_data *data);
void	print_tab(char **tab);
void	print_list_cmd(t_data *data);
void	print_list_env(t_data *data);*/

/*------------sources/exec-------------*/
int		exec(t_data *data);
int		init_exec_data(t_data *data, t_exec *exec_data);
int		convert_env(t_data *data, t_exec *exec_data);
int		alloc_pipes(t_exec *exec_data);
int		init_cmd(t_exec *exec_data, int i);
int		init_redir(t_exec *exec_data, t_cmd *cmd);
int		open_here_doc(const char *delim, char *doc_path);
void	close_here_docs(t_exec *exec_data);
void	apply_redir(t_exec *exec_data);
void	close_pipes_child(t_exec *exec_data);
void	close_pipes_parent(t_exec *exec_data);
void	free_tab(char **tab);
void	free_exec_data(t_exec *exec_data);
void	free_redir(t_redir *redir, int i);
void	dump_truck(t_data *data, char *err_code, int value);
int		open_all_here_docs(t_exec *exec_data);
int		all_docs_size(t_cmd *cmd_lst);
t_cmd	*get_cmd_node(t_exec *exec_data);
void	child_exec(t_exec *exec_data);
int		builtins_hub(t_exec *exec_data);
int		size_redir_list(t_redir *redir);
int		get_ret(int status);
int		wait_them_all(t_exec *exec_data);
void	close_unused_docs(t_exec *exec_data, int fd);
void	do_exec_builtin(t_exec *exec_data, t_cmd *cmd_node);
void	do_exec_cmd_null(t_exec *exec_data, t_cmd *cmd_node);

/*-------------sources/builtins---------*/
/*export*/
int		ft_export(char **tab, t_exec *exec);
void	print_export(t_env *env);
void	new_env_value(char *str, char *name, t_env *env);
void	add_value(t_env *env, char *str);
void	add_env_value(char *str, char *name, t_env *env);
char	**get_env_tab(t_env *env);
char	*get_value(char *str);
char	*get_name(char *str);
char	*res_add(char *tmp, char *str);
char	*get_tab_value(t_env *env);
char	*get_env_value(char *str);
char	*get_env_name(char *str);
int		already_exist(char *str, t_env *env);
int		check_valid_export(char *str);
int		check_equal(char *str);
int		verif(char *str);
int		ft_strcmp(char *s1, char *s2);
int		ft_exit(t_exec *exec_data);
/*unset*/
int		ft_unset(char **tab, t_exec *exec);
void	next_side_2(t_env **head, t_env *node);
void	prev_side_2(t_env *node);
void	two_side_2(t_env *node);
/*env*/
int		ft_env(char **tab, t_exec *exec);
/*PWD*/
int		ft_pwd(t_exec *exec);
/*echo*/
int		ft_echo(char **tab);
void	put_str(char *str, int x);
/*cd*/
int		ft_cd(char **arg, t_env *env);
void	actual_pwd(t_env *env, char *tmp);
int		need_home(char *str);
int		check_valid_cd(char *str);
int		check_valid_old(t_env *env);
int		check_dir(char **arg, t_env *env);
int		go_home(char *str, t_env *env);
int		return_home(t_env *env);
char	*get_env(t_env *env, char *str);
int		check_absolute(char *str);
int		go_absolute(char *str, t_env *env);
int		go_relative(char *str, t_env *env);

/*-------------sources/signaux---------*/
void	init_signals(int i);
void	rl_replace_line(const char *text, int clear_undo);
void	sig_handler(int sig);

/*-------------sources/printers---------*/
void	print_exec_data(t_exec *exec_data);
void	print_cmd_lst(t_exec *exec_data);

#endif
