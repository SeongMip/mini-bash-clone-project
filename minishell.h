/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:08 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/04 20:39:43 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <curses.h>
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <termios.h>
# include <unistd.h>

typedef struct s_env
{
	char				*name;
	char				*value;
	struct s_env		*next;
}						t_env;

typedef struct s_env_list
{
	struct s_env		*head;
}						t_env_list;

typedef struct s_rtn
{
	char				*str;
	struct s_rtn		*next;
}						t_rtn;

typedef struct s_rtn_list
{
	struct s_rtn		*head;
	int					read_fd;
	int					write_fd;
	int					fd[2];
	int					exit_stat;
	char				*home;
	int					sig_c;
	int					export[10];
	int					amb_redir;
	int					fork;
}						t_rtn_list;

typedef struct s_cmd
{
	char				*input;
	struct s_cmd		*next;
}						t_cmd;

typedef struct s_cmd_list
{
	struct s_cmd		*head;
	int					p_num[100];
	int					f_p_num[100];
}						t_cmd_list;

typedef enum e_redir_type
{
	REDIR_IN,
	REDIR_OUT_TRUNC,
	REDIR_OUT_APPEND
}						t_redir_type;

typedef struct s_redir_list
{
	char				*filename;
	t_redir_type		type;
	struct s_redir_list	*next;
}						t_redir_list;

typedef struct s_cmd_redir
{
	t_redir_list		*ordered;
}						t_cmd_redir;

typedef struct s_exec_data
{
	t_cmd_list			*pipeline_lst;
	int					cmd_count;
	char				***all_argv;
	char				**envp;
	t_env_list			*env_lst;
	t_rtn_list			**rtn_lst;
	int					(*pipes)[2];
	t_cmd_redir			*redirections;
	int					ambiguous_flag;
}						t_exec_data;

typedef struct s_mem_node
{
	void				*ptr;
	struct s_mem_node	*next;
}						t_mem_node;

void					ft_strncpy(char *dst, const char *src, int n);
void					ft_strcpy(char *dst, const char *src);
int						ft_strncmp(const char *str1, const char *str2,
							size_t n);
int						ft_strcmp(const char *str1, const char *str2);
void					ft_join(char *s1, char *s2, char *str);
char					*ft_strdup(char *s);
void					pwd(void);
int						ft_strlen(char *s);
// history.c
void					history(void);

char					*ft_strjoin(char *s1, char *s2);
char					*ft_strcjoin(char *s, char c);
void					ft_echo(char *input);
// cd.c
int						cd(char *input, t_env_list *lst, t_rtn_list **rtn_lst);
void					change_pwd(t_env_list *lst, char *s);
char					*change_home(t_env_list *lst);
// cd_2.c
void					cd_home(t_env_list *lst, t_rtn_list **rtn_lst,
							char *old_pwd);
int						do_cd_logic(char *input, t_env_list *lst,
							t_rtn_list **rtn_lst, char *old_pwd);
// export.c
void					ft_export(t_cmd_list **cmd_lst, t_env_list *lst,
							t_rtn_list **rtn_lst);

// export_2.c
char					*find_export(char *s, t_env **tmp);
char					*ch_word(t_env *tmp, int *i);
void					skip_word(char *input, int *i);
char					*check_export(char *input, int *i, t_env_list *lst,
							t_rtn_list **rtn_lst);

// export_3.c
void					all_export(t_env_list *env_lst);
char					*handle_dollar_question(char *s, int *i,
							t_rtn_list **rtn_lst);
char					*handle_export(char *s, char *input, int *i,
							t_env_list *lst);
void					is_combine(int combine, t_env_list *env_lst,
							char **name, char *value);

// export_4.c
int						next_cmd(t_cmd **cmd);
// export_5.c
void					sort_env(t_env **prev, t_env **head, t_env **next_node,
							t_env **tmp);
// sort.c
int						sort(t_rtn_list **rtn_lst, t_env_list *env_lst,
							t_cmd_list **cmd_lst);

// com.c
char					*check_com(t_cmd_list **cmd_lst, char **function);
char					*split_com(char *input);
char					*check_all_com(t_cmd_list **cmd_lst, char **function);

void					find_list(char *input, t_env *env, int i);
// extraction.c
void					print_export_error(char *arg);
void					print_syntx_error(char *arg);
char					*extr_name(char *s, int *i);
char					*extr_value(char *input, int *i, char *s);
// unset.c
void					unset(char *input, t_env_list *lst);

// free.c
void					free_rtn_cmd(t_rtn_list **rtn_lst,
							t_cmd_list **cmd_lst);
// env.c
int						init_env_list(t_env_list *env_lst);
int						ft_env(t_env_list *env_list);
void					free_env(t_env *env);
void					free_env_list(t_env_list *lst);
char					*get_home(t_env_list *env_lst);
// env_2.c
void					add_env_name(t_env *env, char *input);
void					add_env_value(t_env *env, char *input);
void					next_env(t_env **env, t_env_list *lst);
// rtn.c
void					save_rtn(char *input, t_rtn_list **rtn_lst);
void					init_rtn_list(t_rtn_list **rtn_lst,
							t_env_list *env_lst);
void					init_rtn(t_rtn **rtn);
void					init_rtn_list_fork(t_rtn_list **rtn_lst,
							t_env_list *env_lst);

// exit.c
void					ft_exit_0(t_rtn_list **rtn_lst);
void					ft_exit_1(void);
void					ft_exit(t_cmd_list **cmd_lst, t_rtn_list **rtn_lst);

// exit_2.c
void					check_ll(char *str, int flag, int i);
// libft_3.c
char					*ft_strndup(char *s, int i);
void					ft_putstr_fd(char *s, int fd);
char					*ft_strchr(const char *s, int c);
char					*ft_strdup_execute_all(const char *s);

// libft_4.c
size_t					ft_strlcpy(char *dst, const char *src, size_t size);
size_t					ft_strlcat(char *dst, const char *src, size_t size);
char					*ft_itoa(int n);
int						ft_atoi(char *str, int *flag);
// libft_5.c
void					check_negative(char *str, int *i, int *flag);
int						translate_num(char *str, int *i, int *rtn);
void					*ft_memset(void *b, int c, size_t len);
int						ft_isalnum(int c);

char					*dup_com(char *input, int *i);
char					*split(char *input);
int						dup_envp(char *envp[], t_env_list *env_list);
int						init_envp(t_env **env);
char					*dup_bf_sp(char *input);
int						dup_af_sp(char *input);
char					*change_read(char *input);

// heredoc.c
int						check_heredoc(t_cmd_list **cmd_lst,
							t_rtn_list **rtn_lst);
// heredoc_2.c
char					*file_name(t_cmd_list **cmd_lst);
void					check_pipe(t_cmd_list **cmd_lst);
// heredoc_3.c
int						check_sig_c(t_rtn_list **rtn_lst, t_cmd_list **cmd_lst);

// redir.c
int						check_redir(t_cmd_list **cmd_lst, t_rtn_list **rtn_lst);
// redir_2.c
int						in_redir(t_cmd_list **cmd_lst, t_cmd **cmd,
							t_rtn_list **rtn_lst);
int						out_redir(t_cmd_list **cmd_lst, t_cmd **cmd,
							t_rtn_list **rtn_lst);
int						ap_redir(t_cmd_list **cmd_lst, t_cmd **cmd,
							t_rtn_list **rtn_lst);
// signal.c
void					sig_int_pa(int sig);
void					sig_int_ch(int sig);
void					sig_int_fork(int sig);
void					sig_quit_fork(int sig);
// signal_set.c
void					sig_pa_set(void);
void					sig_ch_set(void);
void					sig_fork_set(void);
// cmd.c
int						init_cmd_list(t_cmd_list **cmd_lst);
int						init_cmd(t_cmd **cmd);
void					free_cmd_list(t_cmd_list **lst);
void					del_cmd(t_cmd_list **lst);
// cmd_2.c
int						save_cmd(char *str, t_cmd_list **cmd_lst);
char					*join_cmd(t_cmd_list **cmd_lst);
void					sort_cmd(t_cmd_list **cmd_lst, t_cmd **tmp,
							t_cmd **next, t_cmd **prev);
void					init_p_num(t_cmd_list **cmd_lst);
void					init_f_p_num(t_cmd_list **cmd_lst);
// cmd_3.c
void					del_hash(t_cmd_list **lst);
// execute.c
int						ft_execute(char *s, t_rtn_list **rtn_lst,
							t_env_list *env_lst, t_cmd_list **cmd_lst);
int						dq_builtin_command(char *cmd, char **function);
// parse.c
int						ft_parse(char *input, t_cmd_list **cmd_lst);
void					del_str_quotes(char argc, char **str, char *quotes);
char					*export_check(char *input, t_env_list *env_lst,
							t_rtn_list **rtn_lst);
// parse_2.c
char					*skip_space(char *input);
char					*sort_redir(char *input);
char					*sort_pipe(char *input);
void					redir_check(char input_i, char *redir, char quotes,
							char **str);
void					check_quotes(char *input, int i, char *quotes);
// parse_3.c
char					*skip_space(char *input);
void					del_quotes_cmd(t_cmd *cmd);
void					del_quotes(t_cmd_list **cmd_lst);
void					del_argv_quotes(char **argv);
// parse_4.c
void					check_quote(char *input, int *i, char quotes[2]);
// parse_5.c
void					set_vars(int *i, char **str, char quotes[2]);
void					parse_check(char *quotes, char *input,
							t_rtn_list **rtn_lst);
void					del_heredoc_quotes(char **argv);
void					check_end_quotes(char *input, int i, char *quotes,
							int q[2]);
void					argv_end_quotes(char *input, int i, char *quotes,
							int q[2]);
// parse_6.c
void					check_quotes_num(char *str, int q[2], int j);
void					check_end_q(char *input, int i, char quotes, int q[2]);
void					set_parse_space(char *quotes, char **str, int q[2]);
void					set_quotes(char *quotes, int q[2], int i);
void					set_skip_space(int *i, int *flag, char **str, int q[2]);

// parse_7.c
void					check_flag(char **str, int *flag);
void					change_space(char *input, int *i, int *flag);
int						check_exist_q(int q[2], int *i, int a);
void					del_str_q(char *argv, char **str, char *quotes, int *j);
void					set_del_quotes_cmd(int *i, int q[2], char **str);

// parse_8.c
void					del_argv_qq(char *argv, char **str, char *quotes,
							int *j);
// builtin.c
int						execute_builtin(t_rtn_list **rtn_lst,
							t_env_list *env_lst, t_cmd_list **cmd_lst);
// function.c
void					init_function(char *function[9]);

// execute_all_apply_redir.c
int						apply_redirections(t_cmd_redir *redir,
							int ambiguous_flag);

// execute_all_argv.c
char					***build_all_argv(t_cmd_list *pipeline_lst,
							int cmd_count, t_rtn_list **rtn_lst);
char					*path_error(char *cmd);

// execute_all_argv_utils.c
char					**process_command(t_cmd *cmd, int *j,
							t_rtn_list **rtn_lst);

// execute_all_child.c
void					handle_child_process(int c, int cmd_count,
							int (*pipes)[2], t_exec_data *data);

// execute_all_cmdlist_utils.c
void					del_cmd_execute_all(t_cmd_list **cmd_lst);
int						save_cmd_execute_all(char *input, t_cmd_list **cmd_lst);

// execute_all_env.c
char					**env_list_to_array(t_env_list *env_lst);

// execute_all_execute.c
void					execute_cmd(char **cmd_argv, char **envp,
							t_exec_data *data);

// execute_all_fork.c
int						fork_processes(t_exec_data *data, int (*pipes)[2],
							t_rtn_list **rtn_lst);

// execute_all_main.c
int						execute_all(t_rtn_list **rtn_list, t_env_list *env_lst,
							t_cmd_list **cmd_lst);

// execute_all_parse_redir.c
t_cmd_redir				*parse_command_redirections(t_cmd *cmd_start,
							t_cmd **next_cmd, t_exec_data *data);

// execute_all_path.c
char					*find_command_path(char *cmd_name, char **envp);

// execute_all_pipeline.c
int						extract_pipeline_commands_full(t_cmd_list **cmd_lst,
							t_cmd_list **pipeline_lst);
int						count_commands(t_cmd_list *pipeline_lst);
t_cmd_redir				*extract_redirections(t_cmd_list *pipeline_lst,
							int cmd_count, t_exec_data *data);

// execute_all_pipes.c
void					close_all_pipes(int cmd_count, int (*pipes)[2]);
int						setup_pipes(int cmd_count, int (**pipes)[2]);
void					close_and_reset_fds(t_exec_data *data);

// execute_all_split.c
char					**ft_split(char const *s, char c);

// execute_all_utils.c
int						prepare_arrays_allargv(t_exec_data *data,
							t_env_list *env_lst, t_rtn_list **rtn_lst);
int						setup_pipe_array(t_exec_data *data);
int						execute_builtin_command(char **cmd_argv,
							t_exec_data *data);
int						is_builtin_command(char *cmd, char **function);
int						has_pipe(t_cmd_list *pipeline_lst);

// execute_all_utils2.c
int						is_single_builtin_command(t_cmd_list *cmd_lst,
							char **function);
char					*strip_all_quotes(const char *str);
int						check_redir_token(t_cmd *next, t_cmd *current,
							t_exec_data *data);
char					**split_command(const char *cmd, int i);

// static_linkedlist.c
void					*ft_malloc(size_t size);
void					ft_free_all(void);

// static_get.c
int						*get_sig_c(void);
int						*get_fd(void);
int						*is_forked(void);
char					**get_stored_pwd_ptr(void);
void					update_stored_pwd(void);

#endif
