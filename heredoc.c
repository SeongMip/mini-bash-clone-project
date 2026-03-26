/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:34 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/03 19:44:33 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	hd_child_process(char *eof, int fd)
{
	char	*str;

	while (1)
	{
		str = readline("> ");
		if (!str || !ft_strcmp(eof, str))
		{
			free(str);
			break ;
		}
		write(fd, str, ft_strlen(str));
		write(fd, "\n", 1);
		free(str);
	}
}

static void	heredoc_process(t_rtn_list **rtn_lst, pid_t pid, int fd)
{
	int		wstatus;

	close(fd);
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &wstatus, 0);
	if (WIFEXITED(wstatus))
		(*rtn_lst)->exit_stat = WEXITSTATUS(wstatus);
	else if (WIFSIGNALED(wstatus))
		(*rtn_lst)->exit_stat = 128 + WTERMSIG(wstatus);
	else
		(*rtn_lst)->exit_stat = 1;
	if ((*rtn_lst)->exit_stat == 130)
		(*rtn_lst)->sig_c = 1;
	signal(SIGINT, sig_int_pa);
}

static int	execute_heredoc(t_cmd *cmd, t_rtn_list **rtn_lst, char *file)
{
	pid_t	pid;
	int		fd;

	fd = open(file, O_RDWR | O_CREAT | O_TRUNC, 0777);
	*get_fd() = fd;
	pid = fork();
	if (pid == -1)
		ft_exit_1();
	else if (pid == 0)
	{
		sig_ch_set();
		del_quotes_cmd(cmd);
		close((*rtn_lst)->fd[0]);
		close((*rtn_lst)->fd[1]);
		hd_child_process(cmd->input, fd);
		close(fd);
		ft_free_all();
		exit(0);
	}
	else
		heredoc_process(rtn_lst, pid, fd);
	return (0);
}

static int	set_cmd_next(t_cmd_list **cmd_lst, t_rtn_list **rtn_lst,
							t_cmd **cmd, t_cmd *next)
{
	char	*file;

	if ((*cmd) && (*cmd)->input[0] == '<' && (*cmd)->input[1] == '<'
		&& (*cmd)->input[2] == '\0')
	{
		if (!next)
		{
			ft_putstr_fd("bash: 예기치 않은 토큰 'newline' 근처에서 문법 오류\n", 2);
			return (1);
		}
		else if (next->input[0] == '|')
		{
			ft_putstr_fd("bash: 예기치 않은 토큰 '", 2);
			ft_putstr_fd(next->input, 2);
			ft_putstr_fd("' 근처에서 문법 오류\n", 2);
			(*rtn_lst)->exit_stat = 2;
			return (1);
		}
		file = file_name(cmd_lst);
		execute_heredoc(next, rtn_lst, file);
		(*cmd)->input = ft_strdup("<");
		(*cmd)->next->input = ft_strdup(file);
	}
	return (0);
}

int	check_heredoc(t_cmd_list **cmd_lst, t_rtn_list **rtn_lst)
{
	t_cmd	*cmd;
	t_cmd	*next;

	check_pipe(cmd_lst);
	init_f_p_num(cmd_lst);
	cmd = (*cmd_lst)->head;
	while (cmd)
	{
		next = cmd->next;
		if (check_sig_c(rtn_lst, cmd_lst))
			return (0);
		if (next && next->input[0] == '#')
			next = NULL;
		if (set_cmd_next(cmd_lst, rtn_lst, &cmd, next))
			return (1);
		if (!cmd)
			cmd = next;
		else
			cmd = cmd->next;
	}
	return (0);
}
