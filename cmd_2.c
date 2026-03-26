/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:51 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/29 20:32:48 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	save_cmd(char *str, t_cmd_list **cmd_lst)
{
	t_cmd	*cmd;

	if (!str)
		return (0);
	cmd = (*cmd_lst)->head;
	if (!cmd)
	{
		if (init_cmd(&cmd))
			return (1);
		(*cmd_lst)->head = cmd;
	}
	else
	{
		while (cmd->next)
			cmd = cmd->next;
		if (init_cmd(&(cmd->next)))
			return (1);
		cmd = cmd->next;
	}
	cmd->input = ft_strdup(str);
	return (0);
}

char	*join_cmd(t_cmd_list **lst)
{
	char	*str;
	int		flag;
	char	*tmp;

	str = NULL;
	flag = 0;
	del_quotes(lst);
	while ((*lst)->head)
	{
		if ((*lst)->head->input && (*lst)->head->input[0] == '|')
			break ;
		if (flag == 1)
			str = ft_strcjoin(str, ' ');
		tmp = str;
		str = ft_strjoin(tmp, (*lst)->head->input);
		del_cmd(lst);
		if (!(*lst))
			break ;
		flag = 1;
	}
	return (str);
}

void	sort_cmd(t_cmd_list **cmd_lst, t_cmd **cmd, t_cmd **next, \
				t_cmd **tmp)
{
	if ((!ft_strcmp((*cmd_lst)->head->input, (*cmd)->input)) && \
		(*cmd)->next->next)
		(*cmd_lst)->head = (*cmd)->next->next;
	else if ((!ft_strcmp((*cmd_lst)->head->input, (*cmd)->input)) && \
			!(*cmd)->next->next)
		(*cmd_lst)->head = NULL;
	else
	{
		*tmp = (*cmd_lst)->head;
		while (*tmp && (*tmp)->next != (*cmd))
			*tmp = (*tmp)->next;
		if (*tmp)
			(*tmp)->next = (*next)->next;
	}
	cmd = NULL;
	next = NULL;
}

void	init_p_num(t_cmd_list **lst)
{
	int		i;

	i = 0;
	while (i < 100)
	{
		(*lst)->p_num[i] = 0;
		i++;
	}
}

void	init_f_p_num(t_cmd_list **lst)
{
	int		i;

	i = 0;
	while (i < 100)
	{
		(*lst)->f_p_num[i] = 0;
		i++;
	}
}
