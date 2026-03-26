/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:32 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/29 20:35:33 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*file_name(t_cmd_list **cmd_lst)
{
	int		i;
	int		rtn;
	char	*str;

	i = 0;
	while (i < 100)
	{
		if ((*cmd_lst)->p_num[i] > (*cmd_lst)->f_p_num[i])
		{
			(*cmd_lst)->f_p_num[i] += 1;
			break ;
		}
		i++;
	}
	rtn = 10 * i + (*cmd_lst)->f_p_num[i];
	str = ft_itoa(rtn);
	if (rtn < 10)
		return (ft_strjoin("/tmp/00", str));
	return (ft_strjoin("/tmp/0", str));
}

void	check_pipe(t_cmd_list **cmd_lst)
{
	t_cmd	*cmd;
	int		i;

	cmd = (*cmd_lst)->head;
	i = 0;
	while (cmd)
	{
		while (ft_strcmp(cmd->input, "|"))
		{
			if (ft_strcmp(cmd->input, "<<"))
				(*cmd_lst)->p_num[i] += 1;
			cmd = cmd->next;
			if (!cmd)
				return ;
		}
		i++;
		cmd = cmd->next;
	}
}
