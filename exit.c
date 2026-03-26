/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:22 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/29 20:48:58 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exit_0(t_rtn_list **rtn_lst)
{
	char	*str;
	int		exit_stat;

	str = "exit";
	exit_stat = (*rtn_lst)->exit_stat;
	if (*is_forked() != 1)
		printf("%s\n", str);
	clear_history();
	close((*rtn_lst)->fd[0]);
	close((*rtn_lst)->fd[1]);
	rl_clear_history();
	ft_free_all();
	exit(exit_stat);
}

void	ft_exit_1(void)
{
	clear_history();
	rl_clear_history();
	ft_free_all();
	exit(1);
}

static void	cleanup_and_close(t_rtn_list *rtn_lst)
{
	close(rtn_lst->fd[0]);
	close(rtn_lst->fd[1]);
	ft_free_all();
}

static void	check_next(t_cmd_list **cmd_lst, t_cmd **tmp, t_rtn_list **rtn_lst)
{
	if ((*cmd_lst)->head->next)
		*tmp = (*cmd_lst)->head->next;
	else
		ft_exit_0(rtn_lst);
	return ;
}

void	ft_exit(t_cmd_list **cmd_lst, t_rtn_list **rtn_lst)
{
	t_cmd	*tmp;
	char	*str;
	int		exit_stat;
	int		flag;

	flag = 0;
	tmp = NULL;
	check_next(cmd_lst, &tmp, rtn_lst);
	del_quotes_cmd(tmp);
	exit_stat = ft_atoi(tmp->input, &flag);
	str = "exit";
	if ((*rtn_lst)->fork != 1)
		printf("%s\n", str);
	if (flag)
		ft_putstr_fd("numeric argument required\n", 2);
	clear_history();
	rl_clear_history();
	if (tmp->next && exit_stat != 2)
	{
		ft_putstr_fd("exit: too many arguments\n", 2);
		exit_stat = 1;
	}
	cleanup_and_close(*rtn_lst);
	exit(exit_stat);
}
