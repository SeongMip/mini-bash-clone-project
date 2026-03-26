/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_argv.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:02 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 13:58:45 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	multiple_pipe_error(t_rtn_list **rtn_lst)
{
	ft_putstr_fd("multiple pipe error\n", 2);
	(*rtn_lst)->exit_stat = 42;
}

static char	***allocate_all_argv(int cmd_count)
{
	char	***all_argv;

	all_argv = ft_malloc(sizeof(char **) * cmd_count);
	return (all_argv);
}

char	***build_all_argv(t_cmd_list *pipeline_lst, int cmd_count,
		t_rtn_list **rtn_lst)
{
	char	***all_argv;
	t_cmd	*cmd;
	int		i;
	int		j;

	all_argv = allocate_all_argv(cmd_count);
	cmd = pipeline_lst->head;
	i = -1;
	while (++i < cmd_count)
	{
		j = 0;
		all_argv[i] = process_command(cmd, &j, rtn_lst);
		while (cmd && ft_strcmp(cmd->input, "|") != 0)
			cmd = cmd->next;
		if (cmd && cmd->next)
		{
			cmd = cmd->next;
			if (ft_strcmp(cmd->input, "|") == 0)
			{
				multiple_pipe_error(rtn_lst);
				return (NULL);
			}
		}
	}
	return (all_argv);
}

char	*path_error(char *cmd)
{
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": No such file or directory\n", 2);
	ft_free_all();
	exit(127);
}
