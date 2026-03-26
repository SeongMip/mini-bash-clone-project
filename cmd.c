/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:54 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/29 20:35:07 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	init_cmd_list(t_cmd_list **cmd_lst)
{
	int	i;

	i = 0;
	*cmd_lst = (t_cmd_list *)ft_malloc(sizeof(t_cmd_list));
	(*cmd_lst)->head = NULL;
	while (i < 100)
	{
		(*cmd_lst)->p_num[i] = 0;
		(*cmd_lst)->f_p_num[i] = 0;
		i++;
	}
	return (0);
}

int	init_cmd(t_cmd **cmd)
{
	*cmd = (t_cmd *)ft_malloc(sizeof(t_cmd));
	(*cmd)->input = NULL;
	(*cmd)->next = NULL;
	return (0);
}

void	free_cmd_list(t_cmd_list **lst)
{
	t_cmd	*cmd;
	t_cmd	*next;

	if (!lst || !(*lst))
		return ;
	init_p_num(lst);
	init_f_p_num(lst);
	cmd = (*lst)->head;
	if (!cmd)
	{
		*lst = NULL;
		return ;
	}
	while (cmd)
	{
		next = cmd->next;
		cmd = next;
	}
	*lst = NULL;
}

void	del_cmd(t_cmd_list **lst)
{
	t_cmd	*cmd;

	if (!lst || !(*lst) || !(*lst)->head)
		return ;
	cmd = (*lst)->head;
	if (!(cmd->next))
	{
		(*lst)->head = NULL;
		(*lst) = NULL;
	}
	else
		(*lst)->head = cmd->next;
	cmd->next = NULL;
}
