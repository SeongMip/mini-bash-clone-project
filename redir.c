/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:59 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:23 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_error(t_cmd **cmd, t_cmd_list **cmd_lst, \
								t_rtn_list **rtn_lst)
{
	t_cmd	*next;

	next = (*cmd)->next;
	if (!next || next->input == NULL || next->input[0] == '\0'
		|| next->input[0] == '|' || next->input[0] == '<'
		|| next->input[0] == '>')
	{
		free_cmd_list(cmd_lst);
		(*rtn_lst)->exit_stat = 2;
		if (!next)
		{
			ft_putstr_fd("syntax error near unexpected token 'newline'\n", 2);
			return (1);
		}
		if ((*rtn_lst)->amb_redir == 1)
		{
			ft_putstr_fd(next->input, 2);
			ft_putstr_fd(": ambiguous redirect\n", 2);
		}
		else
			print_syntx_error(next->input);
		return (1);
	}
	return (0);
}

static int	check_redir_group(t_cmd **cmd, t_cmd_list **cmd_lst, \
								t_rtn_list **rtn_lst)
{
	int		i;

	i = 0;
	if ((*cmd)->input[i] == '<')
	{
		if (check_error(cmd, cmd_lst, rtn_lst))
			return (1);
		if ((*cmd)->next->input[0] != '#' && (*cmd)->input[i + 1] == '\0')
			return (in_redir(cmd_lst, cmd, rtn_lst));
		else
			return (1);
	}
	else if ((*cmd)->input[i] == '>')
	{
		if (check_error(cmd, cmd_lst, rtn_lst))
			return (1);
		if ((*cmd)->input[i + 1] == '\0')
			return (out_redir(cmd_lst, cmd, rtn_lst));
		else if ((*cmd)->input[i + 1] == '>' && (*cmd)->input[i + 2] == '\0')
			return (ap_redir(cmd_lst, cmd, rtn_lst));
	}
	return (2);
}

int	check_redir(t_cmd_list **cmd_lst, t_rtn_list **rtn_lst)
{
	t_cmd	*tmp;
	int		rtn;

	if (!(*cmd_lst))
		return (0);
	tmp = (*cmd_lst)->head;
	while (tmp)
	{
		rtn = check_redir_group(&tmp, cmd_lst, rtn_lst);
		if (rtn == 1)
			return (1);
		else if (rtn == 0 && (*cmd_lst))
			tmp = (*cmd_lst)->head;
		else if (*cmd_lst)
			tmp = tmp->next;
		else
			break ;
	}
	return (0);
}
