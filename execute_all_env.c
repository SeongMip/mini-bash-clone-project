/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_env.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:05 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:16 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*create_env_string(char *name, char *value)
{
	char	*env_str;
	size_t	len;

	len = ft_strlen(name) + ft_strlen(value) + 2;
	env_str = ft_malloc(len);
	ft_strlcpy(env_str, name, len);
	ft_strlcat(env_str, "=", len);
	ft_strlcat(env_str, value, len);
	return (env_str);
}

static int	count_env_nodes(t_env_list *env_lst)
{
	int		count;
	t_env	*env_iter;

	count = 0;
	env_iter = env_lst->head;
	while (env_iter)
	{
		count++;
		env_iter = env_iter->next;
	}
	return (count);
}

char	**env_list_to_array(t_env_list *env_lst)
{
	t_env	*env_iter;
	char	**envp;
	int		i;
	int		count;

	count = count_env_nodes(env_lst);
	envp = ft_malloc(sizeof(char *) * (count + 1));
	env_iter = env_lst->head;
	i = 0;
	while (env_iter)
	{
		envp[i] = create_env_string(env_iter->name, env_iter->value);
		env_iter = env_iter->next;
		i++;
	}
	envp[i] = NULL;
	return (envp);
}
