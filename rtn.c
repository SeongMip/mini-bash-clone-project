/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rtn.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:00 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:25 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	save_rtn(char *str, t_rtn_list **rtn_lst)
{
	t_rtn	*rtn;

	rtn = (*rtn_lst)->head;
	if (!rtn)
	{
		init_rtn(&rtn);
		(*rtn_lst)->head = rtn;
	}
	else
	{
		while (rtn->next)
			rtn = rtn->next;
		init_rtn(&(rtn->next));
		rtn = rtn->next;
	}
	rtn->str = ft_strdup(str);
}

void	init_rtn_list(t_rtn_list **rtn_lst, t_env_list *env_lst)
{
	int	i;

	i = 0;
	*rtn_lst = (t_rtn_list *)ft_malloc(sizeof(t_rtn_list));
	(*rtn_lst)->head = NULL;
	(*rtn_lst)->read_fd = -1;
	(*rtn_lst)->write_fd = -1;
	(*rtn_lst)->exit_stat = 0;
	(*rtn_lst)->fd[0] = dup(0);
	(*rtn_lst)->fd[1] = dup(1);
	(*rtn_lst)->home = get_home(env_lst);
	(*rtn_lst)->sig_c = 0;
	(*rtn_lst)->amb_redir = 0;
	(*rtn_lst)->fork = 0;
	while (i < 10)
	{
		(*rtn_lst)->export[i] = 0;
		i++;
	}
}

void	init_rtn_list_fork(t_rtn_list **rtn_lst, t_env_list *env_lst)
{
	int	i;

	i = 0;
	*rtn_lst = (t_rtn_list *)ft_malloc(sizeof(t_rtn_list));
	(*rtn_lst)->head = NULL;
	(*rtn_lst)->read_fd = -1;
	(*rtn_lst)->write_fd = -1;
	(*rtn_lst)->exit_stat = 0;
	(*rtn_lst)->fd[0] = dup(0);
	(*rtn_lst)->fd[1] = dup(1);
	(*rtn_lst)->home = get_home(env_lst);
	(*rtn_lst)->sig_c = 0;
	(*rtn_lst)->amb_redir = 0;
	(*rtn_lst)->fork = 1;
	while (i < 10)
	{
		(*rtn_lst)->export[i] = 0;
		i++;
	}
}

void	init_rtn(t_rtn **rtn)
{
	*rtn = (t_rtn *)ft_malloc(sizeof(t_rtn));
	(*rtn)->str = NULL;
	(*rtn)->next = NULL;
}
