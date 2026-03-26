/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_utils2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:26 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 14:26:58 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**split_command(const char *cmd, int i)
{
	char	**args;

	if (!ft_strchr(cmd, ' ') || i == 1)
	{
		args = ft_malloc(sizeof(char *) * 2);
		args[0] = ft_strdup_execute_all(cmd);
		args[1] = NULL;
		return (args);
	}
	args = ft_split(cmd, ' ');
	return (args);
}

int	is_single_builtin_command(t_cmd_list *cmd_lst, char **function)
{
	t_cmd	*cmd;

	if (!cmd_lst || !cmd_lst->head)
		return (0);
	cmd = cmd_lst->head;
	while (cmd)
	{
		if (cmd->input && cmd->input[0] == '|')
			return (0);
		cmd = cmd->next;
	}
	return (dq_builtin_command(cmd_lst->head->input, function) != 0);
}

char	*strip_all_quotes(const char *str)
{
	char	*res;
	int		i;

	res = NULL;
	i = 0;
	if (!str)
		return (NULL);
	while (str[i])
	{
		if (str[i] != '\'' && str[i] != '\"')
			res = ft_strcjoin(res, str[i]);
		i++;
	}
	return (res);
}

static int	check_redirect_syntax(t_cmd *next)
{
	if (next->input[0] == '|' || next->input[0] == '<' || next->input[0] == '>')
	{
		ft_putstr_fd("syntax error near unexpected token '", 2);
		ft_putstr_fd(next->input, 2);
		ft_putstr_fd("'\n", 2);
		return (1);
	}
	else if (next->input[0] == '#')
	{
		ft_putstr_fd("syntax error near unexpected token 'newline'\n", 2);
		return (1);
	}
	return (0);
}

int	check_redir_token(t_cmd *next, t_cmd *current, t_exec_data *data)
{
	int	syntax_error;

	(void)current;
	if (!next || next->input == NULL || next->input[0] == '\0')
	{
		ft_putstr_fd(next->input, 2);
		ft_putstr_fd(": ambiguous redirect\n", 2);
		data->ambiguous_flag = 1;
		return (0);
	}
	syntax_error = check_redirect_syntax(next);
	if (syntax_error)
		return (syntax_error);
	if ((current->input[0] == '<' || current->input[0] == '>')
		&& next->input[0] == '$')
	{
		ft_putstr_fd(next->input, 2);
		ft_putstr_fd(": ambiguous redirect\n", 2);
		return (2);
	}
	return (0);
}
