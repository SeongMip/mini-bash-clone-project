/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_3.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:53 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:40:57 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	del_hash(t_cmd_list **lst)
{
	t_cmd	*tmp;
	t_cmd	*prev;
	t_cmd	*next;

	if (!lst || !(*lst) || !(*lst)->head)
		return ;
	tmp = (*lst)->head;
	prev = NULL;
	while (tmp)
	{
		next = tmp->next;
		if (tmp->input[0] == '#')
		{
			if (prev)
				prev->next = NULL;
			else
				free_cmd_list(lst);
			break ;
		}
		tmp = next;
		prev = tmp;
	}
}
