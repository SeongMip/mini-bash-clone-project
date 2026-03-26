/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:57 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:04 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_expo(t_env_list	*lst, t_env *env)
{
	t_env	*tmp;

	if (lst->head)
	{
		tmp = lst->head;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = env;
	}
	else
		lst->head = env;
}

void	add_env_name(t_env *env, char *s)
{
	int	n;

	n = ft_strlen(s);
	env->name = (char *)ft_malloc(sizeof(char) * n + 1);
	ft_strncpy(env->name, s, n);
}

void	add_env_value(t_env *env, char *s)
{
	int	n;

	n = ft_strlen(s);
	env->value = (char *)ft_malloc(sizeof(char) * n + 1);
	ft_strncpy(env->value, s, n);
}

void	next_env(t_env **env, t_env_list *lst)
{
	t_env	*tmp;

	tmp = lst->head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = (*env);
}

void	find_list(char *input, t_env *env, int i)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strncmp(input + i, tmp->name, \
			ft_strlen(tmp->name)) == 0)
			break ;
		tmp = tmp->next;
	}
}
