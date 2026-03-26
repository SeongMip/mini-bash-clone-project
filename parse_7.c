/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_7.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 16:23:46 by seongmip          #+#    #+#             */
/*   Updated: 2025/01/30 17:04:56 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	check_flag(char **str, int *flag)
{
	if (*flag)
	{
		*str = ft_strcjoin(*str, ' ');
		*flag = 0;
	}
}

void	change_space(char *input, int *i, int *flag)
{
	if (*i == -1)
		(*i)++;
	while (input[*i] && (input[*i] == ' ' || (input[*i] >= 9
				&& input[*i] <= 13)))
	{
		(*i)++;
		*flag = 1;
	}
}

int	check_exist_q(int q[2], int *i, int a)
{
	if (a == 0)
	{
		if (q[0] == *i)
		{
			q[0] = -1;
			(*i)++;
			return (1);
		}
		return (0);
	}
	else if (a == 1)
	{
		if (q[1] == *i)
		{
			q[1] = -1;
			(*i)++;
			return (1);
		}
		return (0);
	}
	return (0);
}

void	del_str_q(char *argv, char **str, char *quotes, int *j)
{
	int	q[2];
	int	i;

	set_parse_space(quotes, str, q);
	i = 0;
	while (argv[*j])
	{
		if (q[1] == 2147483647)
			check_quotes(argv, i, quotes);
		if (*quotes && q[0] == -1)
			check_end_quotes(argv, *j, quotes, q);
		if (q[1] == 2147483647)
			*str = ft_strcjoin(*str, argv[*j]);
		else if (q[0] != -1 && q[1] != 2147483647 && *j > q[0] && *j <= q[1])
			*str = ft_strcjoin(*str, argv[*j]);
		(*j)++;
	}
}

void	set_del_quotes_cmd(int *i, int q[2], char **str)
{
	*i = 0;
	q[0] = -1;
	q[1] = -1;
	*str = NULL;
}
