/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:25 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/03 20:30:35 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*print_word(char *input, int *i)
{
	char	*str;
	int		j;

	str = NULL;
	j = 0;
	if (input[(*i) + 1] != ' ' && input[(*i) + 1] != '\"' && input[(*i) + 1])
		(*i)++;
	while (input[*i + j] && (input[*i + j] == '?' || ft_isalnum(input[*i + j])))
	{
		str = ft_strcjoin(str, input[*i + j]);
		j++;
	}
	return (str);
}

char	*find_export(char *s, t_env **tmp)
{
	int		i;
	char	*str;

	i = 0;
	str = NULL;
	while (s[i])
	{
		if (s[i] == ' ' || s[i] == '$')
			break ;
		str = ft_strcjoin(str, s[i]);
		i++;
	}
	while (*tmp)
	{
		if (ft_strncmp((*tmp)->name, str, ft_strlen((*tmp)->name)) == 0)
			return (str);
		(*tmp) = (*tmp)->next;
	}
	return (NULL);
}

char	*ch_word(t_env *tmp, int *i)
{
	char	*str;
	int		j;

	str = NULL;
	j = 0;
	while ((tmp->value)[j])
	{
		str = ft_strcjoin(str, tmp->value[j]);
		j++;
	}
	(*i) += (ft_strlen(tmp->name));
	return (str);
}

void	skip_word(char *input, int *i)
{
	if (input[*i] == '$')
		(*i)++;
	while (input[*i] && input[*i] != '$' && input[*i] != ' '
		&& input[*i] != '\'' && input[*i] != '\"')
		(*i)++;
}

char	*check_export(char *input, int *i, t_env_list *lst,
		t_rtn_list **rtn_lst)
{
	char	*s;

	s = print_word(input, i);
	if (!s)
		return (NULL);
	if (s[0] == '?')
		return (handle_dollar_question(s, i, rtn_lst));
	return (handle_export(s, input, i, lst));
}
