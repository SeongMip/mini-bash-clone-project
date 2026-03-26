/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_parse_redir.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:11 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/03 20:11:29 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_redir_list	*add_redirection_ordered(char *filename, t_redir_type type)
{
	t_redir_list	*new;

	new = ft_malloc(sizeof(t_redir_list));
	new->filename = filename;
	new->type = type;
	new->next = NULL;
	return (new);
}

static int	process_input_redirection(t_cmd **current, t_redir_list ***last_ptr,
		t_exec_data *data)
{
	t_cmd	*next;

	next = (*current)->next;
	if (check_redir_token(next, *current, data) == 1)
		return (1);
	del_quotes_cmd(next);
	*(*last_ptr) = add_redirection_ordered(next->input, REDIR_IN);
	*last_ptr = &((*(*last_ptr))->next);
	*current = next->next;
	return (0);
}

static int	process_output_redirection(t_cmd **current,
		t_redir_list ***last_ptr, t_exec_data *data)
{
	t_cmd			*next;
	t_redir_type	type;

	next = (*current)->next;
	if (check_redir_token(next, *current, data) == 1)
		return (1);
	if ((*current)->input[1] == '>' && (*current)->input[2] == '\0')
		type = REDIR_OUT_APPEND;
	else if ((*current)->input[1] == '\0')
		type = REDIR_OUT_TRUNC;
	else
	{
		ft_putstr_fd("cannot redirection\n", 2);
		return (1);
	}
	del_quotes_cmd(next);
	*(*last_ptr) = add_redirection_ordered(next->input, type);
	if (!*(*last_ptr))
		return (1);
	*last_ptr = &((*(*last_ptr))->next);
	*current = next->next;
	return (0);
}

static int	process_redirection(t_cmd **current, t_redir_list ***last_ptr,
		t_exec_data *data)
{
	if (!(*current)->next)
	{
		ft_putstr_fd("syntax error near unexpected token 'newline'\n", 2);
		return (1);
	}
	if ((*current)->input[0] == '<')
		return (process_input_redirection(current, last_ptr, data));
	else if ((*current)->input[0] == '>')
		return (process_output_redirection(current, last_ptr, data));
	return (0);
}

t_cmd_redir	*parse_command_redirections(t_cmd *cmd_start, t_cmd **next_cmd,
		t_exec_data *data)
{
	t_cmd_redir		*redir;
	t_redir_list	**last;
	t_cmd			*current;

	redir = ft_malloc(sizeof(t_cmd_redir));
	redir->ordered = NULL;
	last = &redir->ordered;
	current = cmd_start;
	while (current && ft_strcmp(current->input, "|") != 0)
	{
		if (current->input[0] == '<' || current->input[0] == '>')
		{
			if (process_redirection(&current, &last, data))
				return (NULL);
			continue ;
		}
		current = current->next;
	}
	*next_cmd = current;
	return (redir);
}
