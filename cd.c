/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:07:01 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/04 20:52:18 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	change_oldpwd(t_env_list *lst, char *s)
{
	t_env	*env;

	env = lst->head;
	while (env)
	{
		if (ft_strcmp("OLDPWD", env->name) == 0)
		{
			env->value = NULL;
			env->value = ft_strjoin(env->value, s);
		}
		env = env->next;
	}
}

void	change_pwd(t_env_list *lst, char *s)
{
	t_env	*env;
	char	*str;

	str = getcwd(NULL, 0);
	change_oldpwd(lst, s);
	env = lst->head;
	while (env)
	{
		if (ft_strcmp("PWD", env->name) == 0)
		{
			env->value = ft_strdup(str);
			break ;
		}
		env = env->next;
	}
	free(str);
}

char	*change_home(t_env_list *lst)
{
	t_env	*tmp;

	tmp = lst->head;
	while (tmp)
	{
		if (ft_strcmp(tmp->name, "HOME") == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

static int	check_factor(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] == ' ')
		{
			ft_putstr_fd("cd: too many arguments\n", 2);
			return (1);
		}
		i++;
	}
	return (0);
}

int	cd(char *input, t_env_list *lst, t_rtn_list **rtn_lst)
{
	char	*old_pwd;
	int		status;

	if (check_factor(input))
	{
		(*rtn_lst)->exit_stat = 1;
		return (0);
	}
	old_pwd = getcwd(NULL, 0);
	status = do_cd_logic(input, lst, rtn_lst, old_pwd);
	if (status == 0)
		update_stored_pwd();
	free(old_pwd);
	old_pwd = NULL;
	return (0);
}
