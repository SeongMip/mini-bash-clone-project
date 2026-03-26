/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:11:08 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 19:18:39 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_redirection_only(t_cmd_list *cmd_lst)
{
	t_cmd	*cmd;
	int		expecting_file;

	cmd = cmd_lst->head;
	expecting_file = 0;
	while (cmd)
	{
		if (expecting_file)
		{
			expecting_file = 0;
		}
		else if ((strcmp(cmd->input, "<") == 0 || strcmp(cmd->input, ">") == 0
				|| strcmp(cmd->input, ">>") == 0) && cmd->next
			&& ft_strcmp(cmd->next->input, "|") && cmd->next
			&& ft_strcmp(cmd->next->input, "#"))
		{
			expecting_file = 1;
		}
		else
		{
			return (0);
		}
		cmd = cmd->next;
	}
	return (1);
}

static int	translate_export(t_cmd_list **cmd_lst, t_rtn_list **rtn_lst,
		t_env_list *env_lst)
{
	t_cmd	*cmd;
	t_cmd	*prev;

	cmd = (*cmd_lst)->head;
	prev = NULL;
	while (cmd)
	{
		if (prev && (prev->input[0] == '<' || prev->input[0] == '>'))
			(*rtn_lst)->amb_redir = 1;
		if (cmd->input[0] == '$' && cmd->input[1] && (cmd->input[1] == '>'
				|| cmd->input[1] == '<'))
		{
			ft_putstr_fd("syntax error near unexpected token 'newline'\n", 2);
			(*rtn_lst)->exit_stat = 2;
			return (1);
		}
		cmd->input = export_check(cmd->input, env_lst, rtn_lst);
		prev = cmd;
		cmd = cmd->next;
	}
	del_hash(cmd_lst);
	return (0);
}

static int	check_function(char *str, char **function)
{
	int	i;

	i = 0;
	while (function[i])
	{
		if (ft_strcmp(str, function[i]) == 0)
			return (i);
		i++;
	}
	return (0);
}

int	dq_builtin_command(char *cmd, char **function)
{
	int		i;
	int		q[2];
	char	*str;

	set_del_quotes_cmd(&i, q, &str);
	while (cmd[i])
	{
		if (!(cmd[i]))
			break ;
		if (q[0] == -1 && q[1] == -1)
			check_quotes_num(cmd, q, i);
		if (check_exist_q(q, &i, 0))
			continue ;
		if (check_exist_q(q, &i, 1))
			continue ;
		str = ft_strcjoin(str, cmd[i]);
		i++;
	}
	if (!str)
		str = ft_strdup("");
	if (check_function(str, function))
		return (1);
	return (0);
}

int	ft_execute(char *input, t_rtn_list **rtn_lst, t_env_list *env_lst,
		t_cmd_list **cmd_lst)
{
	char	*function[9];

	if (ft_parse(input, cmd_lst))
		return (1);
	if (!(*cmd_lst)->head)
		return (0);
	if (check_heredoc(cmd_lst, rtn_lst))
		return (1);
	if (translate_export(cmd_lst, rtn_lst, env_lst))
		return (2);
	if (*rtn_lst && (*rtn_lst)->sig_c)
		return (0);
	init_function(function);
	if (!(*cmd_lst) || !(*cmd_lst)->head)
		return (0);
	if ((!has_pipe(*cmd_lst) && (dq_builtin_command((*cmd_lst)->head->input,
					function))) || is_redirection_only(*cmd_lst))
		if (check_redir(cmd_lst, rtn_lst))
			return (1);
	if (!(*cmd_lst))
		return (0);
	execute_all(rtn_lst, env_lst, cmd_lst);
	return (0);
}
