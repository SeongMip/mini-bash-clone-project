/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:06:58 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/04 20:40:01 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cd_home(t_env_list *lst, t_rtn_list **rtn_lst, char *old_pwd)
{
	if (change_home(lst) == NULL)
	{
		ft_putstr_fd("cd: HOME not set\n", 2);
		(*rtn_lst)->exit_stat = 1;
	}
	chdir(change_home(lst));
	change_pwd(lst, old_pwd);
}

int	do_cd_logic(char *input, t_env_list *lst, t_rtn_list **rtn_lst,
		char *old_pwd)
{
	if (input[0] == '\0')
	{
		cd_home(lst, rtn_lst, old_pwd);
	}
	else if (input[0] == '~')
	{
		chdir((*rtn_lst)->home);
		change_pwd(lst, old_pwd);
	}
	else if (chdir(input) != 0)
	{
		perror("cd");
		(*rtn_lst)->exit_stat = 1;
		return (1);
	}
	else
	{
		change_pwd(lst, old_pwd);
	}
	return (0);
}
