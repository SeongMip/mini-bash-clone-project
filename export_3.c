/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_3.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:26 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:42 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	sort_export(t_env_list *tmp_lst, t_env *tmp)
{
	t_env	*prev;
	t_env	*head;
	t_env	*next_node;

	head = tmp_lst->head;
	prev = NULL;
	next_node = NULL;
	while (tmp->next)
	{
		sort_env(&prev, &head, &next_node, &tmp);
		if (tmp->next)
			break ;
	}
}

void	all_export(t_env_list *env_lst)
{
	t_env		*tmp;
	t_env_list	*tmp_lst;

	tmp_lst = env_lst;
	tmp = tmp_lst->head;
	sort_export(tmp_lst, tmp);
	tmp = tmp_lst->head;
	while (tmp)
	{
		if (ft_strcmp((tmp->value), "") == 0)
			printf("declare -x %s\n", tmp->name);
		else
			printf("declare -x %s=\"%s\"\n", tmp->name, tmp->value);
		tmp = tmp->next;
	}
}

char	*handle_dollar_question(char *s, int *i, t_rtn_list **rtn_lst)
{
	size_t	var_len;
	char	*exit_str;
	char	*rest;
	char	*combined;

	var_len = ft_strlen(s);
	*i += var_len;
	exit_str = ft_itoa((*rtn_lst)->exit_stat);
	if (var_len > 1)
	{
		rest = ft_strdup(s + 1);
		combined = ft_strjoin(exit_str, rest);
		return (combined);
	}
	return (exit_str);
}

char	*handle_export(char *s, char *input, int *i, t_env_list *lst)
{
	t_env	*tmp;
	char	*name;
	char	*rtn;

	tmp = lst->head;
	name = find_export(s, &tmp);
	if ((!name && (!tmp || !(tmp->value) || (tmp->value)[0] == '\0'))
		|| ft_strncmp(tmp->name, name, ft_strlen(name)) != 0)
	{
		skip_word(input, i);
		return ("\0");
	}
	else
		rtn = ch_word(tmp, i);
	return (rtn);
}

void	is_combine(int combine, t_env_list *env_lst, char **name, char *value)
{
	t_env	*env;

	env = env_lst->head;
	if (combine)
	{
		while (env)
		{
			if (ft_strcmp(env->name, *name) == 0)
				break ;
			env = env->next;
		}
		if (env)
			env->value = ft_strjoin(env->value, value);
	}
	else
	{
		init_envp(&env);
		add_env_name(env, *name);
		add_env_value(env, value);
		next_env(&env, env_lst);
	}
}
