/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:27 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:44 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	combine_value(char **name)
{
	int		i;
	char	*str;

	i = 0;
	str = NULL;
	while ((*name)[i])
		i++;
	if (i > 0)
		i--;
	if ((*name)[i] == '+' && (*name)[i - 1] != '+')
	{
		i = 0;
		while ((*name)[i] != '+')
		{
			str = ft_strcjoin(str, (*name)[i]);
			i++;
		}
		*name = ft_strdup(str);
	}
	if (!str)
		return (0);
	return (1);
}

static int	dup_check(char **s, t_env_list *lst, char *value, int *combine)
{
	t_env	*env;

	env = lst->head;
	*combine = combine_value(s);
	while (env)
	{
		if (ft_strcmp(*s, env->name) == 0)
		{
			if (!value)
				return (1);
			if (!(*combine))
				unset(*s, lst);
			return (0);
		}
		env = env->next;
	}
	return (0);
}

static void	export_process(t_env_list *env_lst, int *i, char **name,
							t_cmd *cmd)
{
	char	*value;
	int		combine;

	combine = 0;
	value = NULL;
	del_heredoc_quotes(&cmd->input);
	value = extr_value(cmd->input, i, value);
	if (dup_check(name, env_lst, value, &combine))
		return ;
	is_combine(combine, env_lst, name, value);
	return ;
}

static void	set_cmd(t_cmd_list **cmd_lst, t_cmd **cmd)
{
	if ((*cmd_lst)->head->next)
		*cmd = (*cmd_lst)->head->next;
	else
		*cmd = (*cmd_lst)->head;
}

void	ft_export(t_cmd_list **cmd_lst, t_env_list *env_lst,
					t_rtn_list **rtn_lst)
{
	int		i;
	char	*name;
	t_cmd	*cmd;

	set_cmd(cmd_lst, &cmd);
	while (cmd)
	{
		i = 0;
		del_quotes_cmd(cmd);
		name = extr_name(cmd->input, &i);
		if (!name)
		{
			all_export(env_lst);
			return ;
		}
		else if (name[0] == '\0')
		{
			(*rtn_lst)->exit_stat = 1;
			return ;
		}
		export_process(env_lst, &i, &name, cmd);
		if (next_cmd(&cmd))
			break ;
	}
}
