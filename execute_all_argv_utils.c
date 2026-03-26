/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_argv_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 14:06:41 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 19:19:35 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_args_until_pipe(t_cmd *cmd)
{
	int		count;
	t_cmd	*iter;

	count = 0;
	iter = cmd;
	while (iter && ft_strcmp(iter->input, "|") != 0)
	{
		count++;
		iter = iter->next;
	}
	return (count);
}

static void	handle_first_arg_with_spaces(char **argv, t_cmd *cmd, int *count)
{
	char	**split_args;
	int		arg_count;
	char	*str;
	char	quotes;
	int		i;

	i = 0;
	del_str_q(cmd->input, &str, &quotes, &i);
	if (ft_strlen(str) != ft_strlen(cmd->input))
		i = 1;
	split_args = split_command(str, i);
	arg_count = 0;
	while (split_args[arg_count])
	{
		argv[*count] = split_args[arg_count];
		(*count)++;
		arg_count++;
	}
}

static char	**create_argv_array(t_cmd *cmd, int argc)
{
	char	**argv;
	int		count;
	t_cmd	*current;

	count = 0;
	current = cmd;
	argv = ft_malloc(sizeof(char *) * (argc + 10));
	while (current && ft_strcmp(current->input, "|") != 0)
	{
		if ((current->input[0] == '<' || current->input[0] == '>')
			&& current->next)
		{
			current = current->next->next;
			continue ;
		}
		if (count == 0 && ft_strchr(current->input, ' '))
			handle_first_arg_with_spaces(argv, current, &count);
		else
			argv[count++] = ft_strdup_execute_all(current->input);
		current = current->next;
	}
	argv[count] = NULL;
	del_argv_quotes(argv);
	return (argv);
}

char	**process_command(t_cmd *cmd, int *j, t_rtn_list **rtn_lst)
{
	(void)rtn_lst;
	(*j)++;
	(*j)--;
	return (create_argv_array(cmd, count_args_until_pipe(cmd)));
}
