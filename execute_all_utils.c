/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:56 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/27 20:25:36 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	prepare_arrays_allargv(t_exec_data *data, t_env_list *env_lst,
		t_rtn_list **rtn_lst)
{
	data->all_argv = build_all_argv(data->pipeline_lst, data->cmd_count,
			rtn_lst);
	if (!data->all_argv)
		return (1);
	data->envp = env_list_to_array(env_lst);
	if (!data->envp)
	{
		perror("env_list_to_array");
		return (1);
	}
	return (0);
}

int	setup_pipe_array(t_exec_data *data)
{
	if (data->cmd_count > 1)
	{
		if (setup_pipes(data->cmd_count, &data->pipes))
			return (1);
	}
	return (0);
}

int	execute_builtin_command(char **cmd_argv, t_exec_data *data)
{
	t_cmd_list	*tmp_cmd;
	t_rtn_list	*tmp_rtn;
	int			j;

	if (init_cmd_list(&tmp_cmd))
		return (1);
	j = 0;
	while (cmd_argv[j])
	{
		if (save_cmd(cmd_argv[j], &tmp_cmd))
			return (1);
		j++;
	}
	init_rtn_list_fork(&tmp_rtn, data->env_lst);
	if (execute_builtin(&tmp_rtn, data->env_lst, &tmp_cmd))
		return (1);
	close(tmp_rtn->fd[0]);
	close(tmp_rtn->fd[1]);
	return (tmp_rtn->exit_stat);
}

int	is_builtin_command(char *cmd, char **function)
{
	int	i;

	i = 0;
	while (function[i])
	{
		if (ft_strcmp(cmd, function[i]) == 0)
			return (i);
		i++;
	}
	return (0);
}

int	has_pipe(t_cmd_list *cmd_lst)
{
	t_cmd	*cmd;

	cmd = cmd_lst->head;
	while (cmd)
	{
		if (cmd->input && ft_strcmp(cmd->input, "|") == 0)
			return (1);
		cmd = cmd->next;
	}
	return (0);
}
