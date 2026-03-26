/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:56 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:03 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	check_n(char **str, int *flag, int *i)
{
	int	j;

	j = 0;
	if ((*str)[*i] == '-')
	{
		if (ft_strncmp(*str, "-n", 2) == 0)
		{
			*flag = 1;
			(*str) += 2;
			while ((*str)[*i] && (*str)[*i] == 'n')
			{
				(*str)++;
				j++;
			}
			if (j == 0 && !(*str)[*i])
				(*i)--;
			else if ((*str)[*i] != ' ')
			{
				(*str) -= (j + 2);
				*flag = 0;
			}
			else
				(*str)++;
		}
	}
}

void	ft_echo(char *input)
{
	int		i;
	int		flag;
	char	*str;

	flag = 0;
	i = 0;
	str = ft_strdup(input);
	if (str)
	{
		while (str[i])
		{
			check_n(&str, &flag, &i);
			i++;
		}
		if (str)
			write(1, str, ft_strlen(str));
	}
	if (flag == 0)
		write(1, "\n", 1);
}
