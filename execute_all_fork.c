/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_fork.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:08 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:20 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static pid_t	*create_pids(int cmd_count)
{
	pid_t	*pids;

	pids = ft_malloc(sizeof(pid_t) * cmd_count);
	return (pids);
}

static int	handle_fork(t_exec_data *data, int c, int (*pipes)[2])
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		return (perror("fork"), -1);
	if (pid == 0)
		handle_child_process(c, data->cmd_count, pipes, data);
	return (pid);
}

static void	update_exit_status(int wstatus, t_rtn_list **rtn_lst)
{
	if (WIFEXITED(wstatus))
		(*rtn_lst)->exit_stat = WEXITSTATUS(wstatus);
	else if (WIFSIGNALED(wstatus))
	{
		if (WTERMSIG(wstatus) == 13)
			return ;
		(*rtn_lst)->exit_stat = 128 + WTERMSIG(wstatus);
	}
	else
		(*rtn_lst)->exit_stat = 1;
}

static void	wait_children(pid_t *pids, int cmd_count, t_rtn_list **rtn_lst)
{
	int	i;
	int	wstatus;
	int	last_wstatus;

	i = -1;
	while (++i < cmd_count)
	{
		if (waitpid(-1, &wstatus, 0) == pids[cmd_count - 1])
			last_wstatus = wstatus;
	}
	update_exit_status(last_wstatus, rtn_lst);
}

int	fork_processes(t_exec_data *data, int (*pipes)[2], t_rtn_list **rtn_lst)
{
	pid_t	*pids;
	int		i;

	if (ft_strcmp(data->all_argv[0][0], "./minishell") != 0)
		sig_fork_set();
	else
		signal(SIGINT, SIG_IGN);
	pids = create_pids(data->cmd_count);
	if (!pids)
		return (1);
	i = -1;
	while (++i < data->cmd_count)
	{
		pids[i] = handle_fork(data, i, pipes);
		if (pids[i] == -1)
			return (1);
	}
	if (pipes)
		close_all_pipes(data->cmd_count, pipes);
	wait_children(pids, data->cmd_count, rtn_lst);
	sig_pa_set();
	return (0);
}
