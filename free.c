/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:30 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:43:54 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_file_descriptors(t_rtn_list *rtn_lst)
{
	if (rtn_lst->read_fd > 0)
	{
		close(rtn_lst->read_fd);
		rtn_lst->read_fd = -1;
		if (rtn_lst->fd[0] != -1 && dup2(rtn_lst->fd[0], 0) < 0)
		{
			ft_free_all();
			exit(1);
		}
	}
	if (rtn_lst->write_fd > 0)
	{
		close(rtn_lst->write_fd);
		rtn_lst->write_fd = -1;
		if (rtn_lst->fd[1] != -1 && dup2(rtn_lst->fd[1], 1) < 0)
		{
			ft_free_all();
			exit(1);
		}
	}
}

void	free_rtn_cmd(t_rtn_list **rtn_lst, t_cmd_list **cmd_lst)
{
	int	i;

	i = 0;
	if (*rtn_lst)
	{
		handle_file_descriptors(*rtn_lst);
		if ((*rtn_lst)->sig_c == 1)
			(*rtn_lst)->sig_c = 0;
		while (i < 10)
		{
			if ((*rtn_lst)->export[i] == 1)
			{
				(*rtn_lst)->export[i] = 0;
			}
			i++;
		}
	}
	if (*cmd_lst)
		free_cmd_list(cmd_lst);
}
