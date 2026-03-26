/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:33 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:53 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_sig_c(t_rtn_list **rtn_lst, t_cmd_list **cmd_lst)
{
	if ((*rtn_lst)->sig_c == 1)
	{
		(*rtn_lst)->exit_stat = 130;
		init_p_num(cmd_lst);
		init_f_p_num(cmd_lst);
		return (1);
	}
	return (0);
}
