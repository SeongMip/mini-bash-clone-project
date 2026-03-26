/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_pipeline.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:14 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:27 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	extract_pipeline_commands_full(t_cmd_list **cmd_lst,
		t_cmd_list **pipeline_lst)
{
	*pipeline_lst = (t_cmd_list *)ft_malloc(sizeof(t_cmd_list));
	(*pipeline_lst)->head = NULL;
	while ((*cmd_lst)->head)
	{
		if (save_cmd_execute_all((*cmd_lst)->head->input, pipeline_lst))
		{
			return (1);
		}
		del_cmd_execute_all(cmd_lst);
	}
	return (0);
}

int	count_commands(t_cmd_list *pipeline_lst)
{
	int		cmd_count;
	t_cmd	*cmd;

	cmd_count = 1;
	cmd = pipeline_lst->head;
	while (cmd)
	{
		if (ft_strcmp(cmd->input, "|") == 0)
			cmd_count++;
		cmd = cmd->next;
	}
	return (cmd_count);
}

t_cmd_redir	*extract_redirections(t_cmd_list *pipeline_lst, int cmd_count,
		t_exec_data *data)
{
	t_cmd_redir	*redirections;
	t_cmd		*current;
	int			i;
	t_cmd		*next_cmd;
	t_cmd_redir	*temp;

	redirections = ft_malloc(sizeof(t_cmd_redir) * cmd_count);
	ft_memset(redirections, 0, sizeof(t_cmd_redir) * cmd_count);
	current = pipeline_lst->head;
	i = 0;
	while (current && i < cmd_count)
	{
		temp = parse_command_redirections(current, &next_cmd, data);
		if (!temp)
			return (NULL);
		redirections[i] = *temp;
		while (current && ft_strcmp(current->input, "|") != 0)
			current = current->next;
		if (current)
			current = current->next;
		i++;
	}
	return (redirections);
}
