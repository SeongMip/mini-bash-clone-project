/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:59 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:06 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	init_env_list(t_env_list *env_lst)
{
	env_lst = (t_env_list *)ft_malloc(sizeof(t_env_list));
	env_lst->head = NULL;
	return (0);
}

int	ft_env(t_env_list *env_lst)
{
	t_env	*tmp;

	if (!env_lst)
	{
		if (init_env_list(env_lst))
			return (1);
	}
	tmp = env_lst->head;
	while (tmp)
	{
		if (ft_strcmp((tmp->value), ""))
			printf("%s=%s\n", tmp->name, tmp->value);
		tmp = tmp->next;
	}
	return (0);
}

void	free_env(t_env *env)
{
	env->name = NULL;
	env->value = NULL;
	env = NULL;
}

void	free_env_list(t_env_list *lst)
{
	t_env	*env;
	t_env	*next;

	env = lst->head;
	if (env)
	{
		while (env->next)
		{
			next = env->next;
			free_env(env);
			env = next;
		}
		free_env(env);
	}
}

char	*get_home(t_env_list *env_lst)
{
	t_env	*tmp;

	tmp = env_lst->head;
	while (tmp)
	{
		if (ft_strcmp(tmp->name, "HOME") == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}
