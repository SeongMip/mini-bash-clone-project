/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:53 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 16:33:25 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*skip_space(char *input)
{
	int		i;
	char	*str;
	int		flag;
	int		q[2];

	set_skip_space(&i, &flag, &str, q);
	while (input[++i])
	{
		if (q[1] < i)
			set_quotes("", q, 1);
		if (!flag && (q[1] < i || q[1] == 2147483647))
			change_space(input, &i, &flag);
		check_flag(&str, &flag);
		if (!input[i])
			break ;
		if (i != q[2] && (input[i] == '\'' || input[i] == '\"'))
			check_end_q(input, i, input[i], q);
		str = ft_strcjoin(str, input[i]);
	}
	return (str);
}

void	del_quotes_cmd(t_cmd *cmd)
{
	int		i;
	int		q[2];
	char	*str;

	set_del_quotes_cmd(&i, q, &str);
	if (!cmd)
		return ;
	while (cmd->input[i])
	{
		if (!(cmd->input[i]))
			break ;
		if (q[0] == -1 && q[1] == -1)
			check_quotes_num(cmd->input, q, i);
		if (check_exist_q(q, &i, 0))
			continue ;
		if (check_exist_q(q, &i, 1))
			continue ;
		str = ft_strcjoin(str, cmd->input[i]);
		i++;
	}
	if (!str)
		str = ft_strdup("");
	cmd->input = str;
}

void	del_argv_quotes(char **argv)
{
	int		i;
	int		j;
	char	*str;
	char	quotes;

	if (!argv && (*argv))
		return ;
	i = 0;
	while (argv[i])
	{
		j = 0;
		del_argv_qq(argv[i], &str, &quotes, &j);
		argv[i] = str;
		i++;
	}
}

void	del_quotes(t_cmd_list **cmd_lst)
{
	t_cmd	*cmd;

	cmd = (*cmd_lst)->head;
	while (cmd)
	{
		del_quotes_cmd(cmd);
		cmd = cmd->next;
	}
}

char	*sort_redir(char *input)
{
	char	redir;
	char	quotes;
	int		i;
	char	*str;

	i = 0;
	str = NULL;
	quotes = '\0';
	redir = '\0';
	while (input[i])
	{
		check_quotes(input, i, &quotes);
		redir_check(input[i], &redir, quotes, &str);
		str = ft_strcjoin(str, input[i]);
		i++;
	}
	return (str);
}
