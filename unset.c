/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:06 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:33 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	unset(char *input, t_env_list *lst)
{
	t_env	*tmp;
	t_env	*prev;
	char	*s;

	s = dup_bf_sp(input);
	if (!s)
		return ;
	tmp = lst->head;
	prev = NULL;
	while (tmp)
	{
		if (ft_strcmp(s, tmp->name) == 0)
		{
			if (prev)
				prev->next = tmp->next;
			free_env(tmp);
			break ;
		}
		prev = tmp;
		tmp = tmp->next;
	}
	if (dup_af_sp(input) < ft_strlen(input) && input[dup_af_sp(input)])
		unset(input + dup_af_sp(input), lst);
}
