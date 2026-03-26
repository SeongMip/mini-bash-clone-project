/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:03 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 19:15:31 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	subtract_com(char *input, char *s, t_env_list *env_lst,
						t_rtn_list **rtn_lst)
{
	char	*str;

	str = split(input);
	if (!ft_strncmp(s, "echo", 4))
		ft_echo(str);
	else if (!ft_strncmp(s, "unset", 5))
		unset(str, env_lst);
	else if (!ft_strncmp(s, "cd", 2)
		&& input[2] && !input[3] && input[2] == ' ')
		return (0);
	else if (!ft_strncmp(s, "cd", 2))
		cd(str, env_lst, rtn_lst);
	return (0);
}

int	sort(t_rtn_list **rtn_lst, t_env_list *env_lst, \
			t_cmd_list **cmd_lst)
{
	char	*s;
	char	*str;
	char	*function[9];

	init_function(function);
	s = check_com(cmd_lst, function);
	(*rtn_lst)->exit_stat = 0;
	if (!ft_strncmp(s, "exit", 4))
		ft_exit(cmd_lst, rtn_lst);
	else if (!ft_strncmp(s, "export", 6))
		ft_export(cmd_lst, env_lst, rtn_lst);
	str = join_cmd(cmd_lst);
	if (!ft_strncmp(s, "history", 7))
		history();
	else if (!ft_strncmp(s, "pwd", 3))
		pwd();
	else if (!ft_strncmp(s, "env", 3))
		(*rtn_lst)->exit_stat = ft_env(env_lst);
	else
	{
		if (subtract_com(str, s, env_lst, rtn_lst))
			return (1);
	}
	str = NULL;
	return (0);
}
