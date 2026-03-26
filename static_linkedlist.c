/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   static_linkedlist.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:05 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/27 12:21:06 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_mem_node	**get_allocation_list(void)
{
	static t_mem_node	*allocations = NULL;

	return (&allocations);
}

void	*ft_malloc(size_t size)
{
	void		*ptr;
	t_mem_node	*new_node;
	t_mem_node	**allocations;

	ptr = malloc(size);
	if (!ptr)
		ft_exit_1();
	new_node = malloc(sizeof(t_mem_node));
	if (!new_node)
	{
		free(ptr);
		ft_exit_1();
	}
	new_node->ptr = ptr;
	allocations = get_allocation_list();
	new_node->next = *allocations;
	*allocations = new_node;
	return (ptr);
}

void	ft_free_all(void)
{
	t_mem_node	**allocations;
	t_mem_node	*cur;
	t_mem_node	*next;

	allocations = get_allocation_list();
	cur = *allocations;
	while (cur)
	{
		next = cur->next;
		free(cur->ptr);
		free(cur);
		cur = next;
	}
	*allocations = NULL;
}
