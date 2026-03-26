/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_main.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:10 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 14:39:38 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	setup_execution(t_cmd_list **cmd_lst, t_exec_data *data,
		t_env_list *env_lst, t_rtn_list **rtn_lst)
{
	if (!cmd_lst || !*cmd_lst || !(*cmd_lst)->head)
		return (0);
	if (extract_pipeline_commands_full(cmd_lst, &data->pipeline_lst))
		return (1);
	data->cmd_count = count_commands(data->pipeline_lst);
	if (data->cmd_count == 0)
	{
		return (0);
	}
	if (prepare_arrays_allargv(data, env_lst, rtn_lst))
	{
		return (1);
	}
	return (2);
}

static void	init_exec_data(t_exec_data *data, t_env_list *env_lst,
		t_rtn_list **rtn_lst)
{
	data->pipeline_lst = NULL;
	data->cmd_count = 0;
	data->all_argv = NULL;
	data->envp = NULL;
	data->env_lst = env_lst;
	data->rtn_lst = rtn_lst;
	data->pipes = NULL;
	data->ambiguous_flag = 0;
}

static void	append_empty_string_if_exported(t_rtn_list *rtn, t_exec_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < 10)
	{
		if (rtn->export[i] == 1 && data->all_argv && !data->all_argv[0])
		{
			j = 0;
			while (data->all_argv[i][j])
				j++;
			data->all_argv[i][j] = ft_strdup("");
		}
		i++;
	}
}

static int	setup_redirections_and_pipes(t_rtn_list **rtn_lst,
		t_exec_data *data)
{
	data->redirections = extract_redirections(data->pipeline_lst,
			data->cmd_count, data);
	if (!data->redirections)
	{
		(*rtn_lst)->exit_stat = 2;
		return (1);
	}
	if (data->cmd_count > 1)
	{
		if (setup_pipes(data->cmd_count, &data->pipes))
			return (1);
	}
	if (data->cmd_count == 1 && data->ambiguous_flag == 1)
	{
		(*rtn_lst)->exit_stat = 1;
		return (1);
	}
	return (0);
}

int	execute_all(t_rtn_list **rtn_lst, t_env_list *env_lst, t_cmd_list **cmd_lst)
{
	t_exec_data	data;
	char		*function[9];
	int			setup_result;

	if ((*cmd_lst)->head && (*cmd_lst)->head->input[0] == '|')
	{
		ft_putstr_fd("syntax error near unexpected token '|'\n", 2);
		(*rtn_lst)->exit_stat = 2;
		return (1);
	}
	init_function(function);
	while ((*cmd_lst)->head && (*cmd_lst)->head->input[0] == '\0')
		(*cmd_lst)->head = (*cmd_lst)->head->next;
	if (is_single_builtin_command(*cmd_lst, function))
		return (execute_builtin(rtn_lst, env_lst, cmd_lst));
	init_exec_data(&data, env_lst, rtn_lst);
	setup_result = setup_execution(cmd_lst, &data, env_lst, rtn_lst);
	append_empty_string_if_exported(*rtn_lst, &data);
	if (setup_result != 2)
		return (setup_result);
	if (setup_redirections_and_pipes(rtn_lst, &data))
		return (1);
	if (fork_processes(&data, data.pipes, rtn_lst))
		return (1);
	return (0);
}
