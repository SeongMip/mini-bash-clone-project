/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:52 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:11 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	check_last_str(char **str)
{
	int	i;

	i = 0;
	if (!(*str))
		return ;
	while ((*str)[i])
		i++;
	if (i > 2 && (*str)[i - 2] == ' ' && (*str)[i - 1] == '>' \
		&& (*str)[i] == '|')
		return ;
	else if (i > 1 && (*str)[i - 1] != ' ' && \
			(*str)[i - 1] != '<' && (*str)[i - 1] != '>')
		*str = ft_strcjoin(*str, ' ');
}

void	check_quotes(char *input, int i, char *quotes)
{
	if (input[i] == '\'' || input[i] == '\"')
	{
		if (*quotes != '\0' && *quotes == input[i])
			*quotes = '\0';
		else if (*quotes == '\0')
			*quotes = input[i];
	}
}

void	redir_check(char input_i, char *redir, char quotes, char **str)
{
	if (quotes == '\0' && (input_i == '<' || input_i == '>'))
	{
		*redir = input_i;
		check_last_str(str);
	}
	else if (quotes == '\0' && *redir && input_i == ' ')
		*redir = '\0';
	else if (quotes == '\0' && *redir && input_i != ' ' \
				&& (input_i != '<' || input_i != '>'))
	{
		*str = ft_strcjoin(*str, ' ');
		*redir = '\0';
	}
	else if (quotes && *redir && input_i == quotes)
	{
		*str = ft_strcjoin(*str, ' ');
		*redir = '\0';
	}
}

static int	pipe_check(char input_i, char quotes, char **str)
{
	if (quotes == '\0' && input_i == '|')
	{
		check_last_str(str);
		return (1);
	}
	return (0);
}

char	*sort_pipe(char *input)
{
	char	quotes;
	int		i;
	char	*str;

	i = 0;
	str = NULL;
	quotes = '\0';
	while (input[i])
	{
		check_quotes(input, i, &quotes);
		if (pipe_check(input[i], quotes, &str) && input[i + 1])
		{
			str = ft_strcjoin(str, input[i]);
			str = ft_strcjoin(str, ' ');
		}
		else
			str = ft_strcjoin(str, input[i]);
		i++;
	}
	return (str);
}
