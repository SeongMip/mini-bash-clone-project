/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_6.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 16:23:43 by seongmip          #+#    #+#             */
/*   Updated: 2025/02/04 13:34:47 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	check_end_q(char *input, int i, char quotes, int q[2])
{
	int	j;

	j = 0;
	while (input[i + j])
	{
		if (q[0] == -1 && input[i + j] == quotes)
			q[0] = i + j;
		else if (q[0] != -1 && input[i + j] == quotes)
		{
			q[1] = i + j;
			break ;
		}
		j++;
	}
}

void	check_quotes_num(char *str, int q[2], int j)
{
	int		i;
	char	quotes;

	i = 0;
	quotes = '\0';
	while (str[j + i])
	{
		if (!quotes && (str[j + i] == '\'' || str[j + i] == '\"'))
		{
			quotes = str[j + i];
			q[0] = j + i;
		}
		else if (quotes && str[j + i] == quotes)
		{
			q[1] = j + i;
			break ;
		}
		i++;
	}
	if (q[1] == -1)
		q[0] = -1;
}

void	set_parse_space(char *quotes, char **str, int q[2])
{
	set_quotes(quotes, q, 0);
	*str = NULL;
}

void	set_skip_space(int *i, int *flag, char **str, int q[2])
{
	*i = -1;
	*flag = 0;
	*str = NULL;
	set_quotes("", q, 1);
}

void	set_quotes(char *quotes, int q[2], int i)
{
	if (i == 0)
	{
		*quotes = '\0';
		q[0] = -1;
		q[1] = 2147483647;
	}
	else if (i == 1)
	{
		q[0] = -1;
		q[1] = 2147483647;
	}
}
