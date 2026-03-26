/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_org.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:07 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:34 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*split(char *input)
{
	char	*s;
	int		i;

	i = 0;
	while (input[i] && ((input[i] < 9 || input[i] > 13) && input[i] != ' '))
		i++;
	if (input[i] && input[i] == ' ')
		i++;
	s = (char *)ft_malloc(sizeof(char) + ft_strlen(input) - i + 1);
	ft_strcpy(s, input + i);
	return (s);
}

char	*dup_com(char *input, int *i)
{
	char	*s;

	s = NULL;
	while (input[*i] != '$' && input[*i])
	{
		s = ft_strcjoin(s, input[*i]);
		(*i)++;
	}
	return (s);
}

char	*dup_bf_sp(char *input)
{
	char	*s;
	int		i;

	s = NULL;
	i = 0;
	while (input[i])
	{
		if (input[i] == ' ')
			break ;
		s = ft_strcjoin(s, input[i]);
		i++;
	}
	return (s);
}

int	dup_af_sp(char *input)
{
	int		i;

	i = 0;
	while (input[i] && (input[i] != ' ' && (input[i] < 9 || input[i] > 13)))
		i++;
	if (i == 0)
		return (0);
	i++;
	return (i);
}
