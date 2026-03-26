/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_5.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:55 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 14:19:44 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_vars(int *i, char **str, char quotes[2])
{
	*i = 0;
	*str = NULL;
	quotes[0] = '\0';
	quotes[1] = '\0';
}

void	parse_check(char *quotes, char *input, t_rtn_list **rtn_lst)
{
	int	i;
	int	j;
	int	flag;

	i = 0;
	j = 0;
	flag = 0;
	if (quotes[0] == '\"' || !quotes[0])
	{
		while (input[i])
		{
			if (input[i] == '|')
				j++;
			if (input[i] == '$')
				flag = 1;
			i++;
		}
		if (flag == 1)
			(*rtn_lst)->export[j] = 1;
	}
}

void	del_heredoc_quotes(char **argv)
{
	int		i;
	char	*str;
	char	quotes;

	if (!argv && (*argv))
		return ;
	i = 0;
	quotes = '\0';
	str = NULL;
	while ((*argv)[i])
	{
		del_str_quotes((*argv)[i], &str, &quotes);
		if (str == NULL)
			str = ft_strdup("");
		i++;
	}
	*argv = str;
}

void	check_end_quotes(char *input, int i, char *quotes, int q[2])
{
	int	j;

	j = 0;
	while (input[i + j])
	{
		if (q[0] == -1 && input[i + j] == *quotes)
			q[0] = i + j;
		else if (q[0] != -1 && input[i + j] == *quotes)
		{
			q[1] = i + j - 1;
			*quotes = '\0';
			break ;
		}
		j++;
	}
}

void	argv_end_quotes(char *input, int i, char *quotes, int q[2])
{
	int	j;

	j = 0;
	while (input[i + j])
	{
		if (q[0] == -1 && input[i + j] == *quotes)
			q[0] = i + j;
		else if (q[0] != -1 && input[i + j] == *quotes)
		{
			q[1] = i + j;
			*quotes = '\0';
			break ;
		}
		j++;
	}
}
