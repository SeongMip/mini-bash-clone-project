/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_5.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 18:18:27 by seongmip          #+#    #+#             */
/*   Updated: 2025/02/04 18:18:29 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sort_env(t_env **prev, t_env **head, t_env **next_node, t_env **tmp)
{
	if ((*tmp)->next)
		return ;
	(*next_node) = (*tmp)->next;
	if ((ft_strcmp((*tmp)->name, (*tmp)->next->name)) > 0)
	{
		(*tmp)->next = (*next_node)->next;
		(*next_node)->next = *tmp;
		if (*tmp == *head)
			*head = *next_node;
		else
		{
			*prev = *head;
			while ((*prev)->next != *tmp)
				*prev = (*prev)->next;
			(*prev)->next = *next_node;
		}
		*tmp = *head;
	}
	else
		*tmp = *next_node;
}
