/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extraction.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:28 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/03 20:29:46 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_export_error(char *arg)
{
	ft_putstr_fd("export: '", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
}

void	print_syntx_error(char *arg)
{
	ft_putstr_fd("syntax error near unexpected token '", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd("'\n", 2);
}

static char	*set_buf(char *s, int *i)
{
	print_export_error(s + *i);
	return ("");
}

char	*extr_name(char *s, int *i)
{
	char	*str;

	str = NULL;
	if (ft_strcmp(s, "export") == 0)
		return (NULL);
	while (s[*i])
	{
		if (s[*i] == '=' && *i != 0)
			return (str);
		if (s[0] == '=' || (*i == 0 && (s[*i] >= '0' && s[*i] <= '9'))
			|| s[*i] == '/')
		{
			print_export_error(s);
			return ("");
		}
		if (!ft_isalnum(s[*i]))
			return (set_buf(s, i));
		str = ft_strcjoin(str, s[*i]);
		(*i)++;
	}
	return (str);
}

char	*extr_value(char *input, int *i, char *str)
{
	while (input[*i] == ' ' && (input[*i] >= 9 && input[*i] <= 13))
		(*i)++;
	while (input[*i])
	{
		if (input[*i] == '=')
		{
			(*i)++;
			while (input[*i])
			{
				str = ft_strcjoin(str, input[*i]);
				if (input[(*i)] == ' ')
					while (input[(*i) + 1] == ' ')
						(*i)++;
				(*i)++;
			}
			return (str);
		}
		(*i)++;
	}
	return (NULL);
}
