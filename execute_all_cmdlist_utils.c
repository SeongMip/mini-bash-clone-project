/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_cmdlist_utils.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:04 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:14 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	del_cmd_execute_all(t_cmd_list **cmd_lst)
{
	if ((*cmd_lst)->head == NULL)
		return ;
	(*cmd_lst)->head = (*cmd_lst)->head->next;
}

int	save_cmd_execute_all(char *input, t_cmd_list **cmd_lst)
{
	t_cmd	*new_cmd;
	t_cmd	*iter;

	new_cmd = ft_malloc(sizeof(t_cmd));
	new_cmd->input = ft_strdup_execute_all(input);
	if (!new_cmd->input)
	{
		return (1);
	}
	new_cmd->next = NULL;
	if ((*cmd_lst)->head == NULL)
	{
		(*cmd_lst)->head = new_cmd;
	}
	else
	{
		iter = (*cmd_lst)->head;
		while (iter->next != NULL)
			iter = iter->next;
		iter->next = new_cmd;
	}
	return (0);
}
