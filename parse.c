/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:56 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:17 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*export_check(char *input, t_env_list *env_lst, t_rtn_list **rtn_lst)
{
	int		i;
	char	*str;
	char	quotes[2];
	char	*export;

	set_vars(&i, &str, quotes);
	while (input[i])
	{
		check_quote(input, &i, quotes);
		if (input[i] == '$' && (quotes[0] == '\"' || (quotes[0] == '\0'
					&& quotes[1] == '\0')))
		{
			parse_check(quotes, input, rtn_lst);
			export = check_export(input, &i, env_lst, rtn_lst);
			str = ft_strjoin(str, export);
			if (export)
				continue ;
		}
		if (input[i] == '\0')
			break ;
		str = ft_strcjoin(str, input[i]);
		i++;
	}
	return (str);
}

char	*is_pipe(char *input, int *i)
{
	char	*str;

	str = NULL;
	if (input[*i] == '|')
	{
		str = ft_strcjoin(str, '|');
		(*i)++;
	}
	return (str);
}

static char	*parse_space(char *input, int *i)
{
	char	quotes;
	char	*str;
	int		q[2];

	set_parse_space(&quotes, &str, q);
	str = is_pipe(input, i);
	if (str)
		return (str);
	while (input[*i])
	{
		check_quotes(input, *i, &quotes);
		if (quotes && q[0] == -1)
			check_end_quotes(input, *i, &quotes, q);
		if (*i > q[1])
			set_quotes(&quotes, q, 0);
		if ((q[0] > *i || q[0] == -1) && q[1] == 2147483647
			&& (input[*i] == ' ' || input[*i] == '|'))
			break ;
		if (*i <= q[1])
			str = ft_strcjoin(str, input[*i]);
		(*i)++;
	}
	return (str);
}

int	ft_parse(char *input, t_cmd_list **cmd_lst)
{
	char	*str;
	char	*rtn;
	int		i;

	str = skip_space(input);
	if (!str)
		return (0);
	rtn = sort_redir(str);
	str = sort_pipe(rtn);
	i = 0;
	while (str[i])
	{
		rtn = parse_space(str, &i);
		if (!rtn)
		{
			i++;
			continue ;
		}
		if (save_cmd(rtn, cmd_lst))
			return (1);
		if (str[i])
			i++;
	}
	return (0);
}

void	del_str_quotes(char argc, char **str, char *quotes)
{
	int	flag;

	flag = 0;
	if (argc == '\'' || argc == '\"')
	{
		flag = 1;
		if (!(*quotes))
			*quotes = argc;
		else if (*quotes == argc)
			*quotes = '\0';
		else
			flag = 0;
	}
	if (!flag)
		*str = ft_strcjoin(*str, argc);
}
