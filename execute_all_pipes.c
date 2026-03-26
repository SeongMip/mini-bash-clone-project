/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_pipes.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:15 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/26 14:49:30 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_and_reset_fds(t_exec_data *data)
{
	close((*data->rtn_lst)->fd[0]);
	close((*data->rtn_lst)->fd[1]);
	(*data->rtn_lst)->fd[0] = -1;
	(*data->rtn_lst)->fd[1] = -1;
}

void	close_all_pipes(int cmd_count, int (*pipes)[2])
{
	int	p;

	p = 0;
	while (p < cmd_count - 1)
	{
		close(pipes[p][0]);
		close(pipes[p][1]);
		p++;
	}
}

static void	close_pipe_fds(int (**pipes)[2], int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		close((*pipes)[i][0]);
		close((*pipes)[i][1]);
		i++;
	}
}

static int	cleanup_pipes(int (**pipes)[2], int count)
{
	close_pipe_fds(pipes, count);
	return (1);
}

int	setup_pipes(int cmd_count, int (**pipes)[2])
{
	int	i;

	*pipes = ft_malloc(sizeof(int [2]) * (cmd_count - 1));
	i = 0;
	while (i < cmd_count - 1)
	{
		if (pipe((*pipes)[i]) == -1)
		{
			perror("pipe");
			return (cleanup_pipes(pipes, i));
		}
		i++;
	}
	return (0);
}
