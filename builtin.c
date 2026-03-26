/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:06:54 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:40:46 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_builtin(t_cmd_list **cmd_lst)
{
	char	*str;
	char	*function[9];

	init_function(function);
	str = check_com(cmd_lst, function);
	if (!str)
		return (1);
	return (0);
}

int	execute_builtin(t_rtn_list **rtn_lst, t_env_list *env_lst, \
						t_cmd_list **cmd_lst)
{
	if (is_builtin(cmd_lst))
		return (0);
	if (sort(rtn_lst, env_lst, cmd_lst))
		return (1);
	if ((*cmd_lst) && ft_strcmp((*cmd_lst)->head->input, "|") == 0)
		del_cmd(cmd_lst);
	return (0);
}
