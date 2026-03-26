/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_child.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:03 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/27 12:25:05 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	safe_dup2(int old_fd, int new_fd)
{
	if (dup2(old_fd, new_fd) < 0)
	{
		perror("dup2");
		ft_free_all();
		exit(1);
	}
	close(old_fd);
}

static void	apply_child_redirections(int c, t_exec_data *data)
{
	t_cmd_redir	*redir;
	int			status;

	if (data->redirections)
	{
		redir = &data->redirections[c];
		status = apply_redirections(redir, data->ambiguous_flag);
		if (status != 0)
		{
			close((*data->rtn_lst)->fd[0]);
			close((*data->rtn_lst)->fd[1]);
			close_all_pipes(data->cmd_count, data->pipes);
			ft_free_all();
			exit(1);
		}
	}
}

static void	setup_child_fd(int c, int cmd_count, int (*pipes)[2],
		t_exec_data *data)
{
	if (c > 0)
		safe_dup2(pipes[c - 1][0], STDIN_FILENO);
	if (c < cmd_count - 1)
		safe_dup2(pipes[c][1], STDOUT_FILENO);
	apply_child_redirections(c, data);
	close_all_pipes(cmd_count, pipes);
}

void	handle_child_process(int c, int cmd_count, int (*pipes)[2],
		t_exec_data *data)
{
	*is_forked() = 1;
	setup_child_fd(c, cmd_count, pipes, data);
	execute_cmd(data->all_argv[c], data->envp, data);
}
