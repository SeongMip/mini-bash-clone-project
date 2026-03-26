/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envp.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:00 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:07 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	init_envp(t_env **env)
{
	*env = (t_env *)ft_malloc(sizeof(t_env));
	(*env)->name = NULL;
	(*env)->value = NULL;
	(*env)->next = NULL;
	return (0);
}

static int	dup_name(char *name, t_env **env)
{
	int		i;
	char	*s;

	i = 0;
	s = NULL;
	while (name[i] != '=')
	{
		s = ft_strcjoin(s, name[i]);
		if (!s)
			return (1);
		i++;
	}
	(*env)->name = s;
	return (0);
}

static void	dup_value(char *value, t_env **env)
{
	int	i;
	int	j;

	i = 0;
	j = ft_strlen(value);
	while (value[i] != '=')
		i++;
	i += 1;
	(*env)->value = (char *)ft_malloc(sizeof(char) * (j - i) + 1);
	ft_strcpy((*env)->value, value + i);
}

int	dup_envp(char *envp[], t_env_list *env_list)
{
	int		i;
	t_env	*env;
	t_env	*tmp;

	i = 0;
	while (envp[i])
	{
		if (init_envp(&env))
			return (1);
		if (dup_name(envp[i], &env))
			return (1);
		dup_value(envp[i], &env);
		if (i > 0)
			tmp->next = env;
		else
			env_list->head = env;
		tmp = env;
		i++;
	}
	return (0);
}
