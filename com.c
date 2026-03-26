/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   com.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:55 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/30 17:04:49 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*check_all_com(t_cmd_list **cmd_lst, char **function)
{
	int		i;
	int		j;
	int		k;
	char	*input;

	i = 0;
	input = (*cmd_lst)->head->input;
	while (i < 8)
	{
		k = 0;
		while (input && ((input[k] >= 9 && input[k] <= 13) || input[k] == ' '))
			k++;
		j = ft_strlen(function[i]);
		if (!ft_strncmp(input + k, function[i], j) && input[j] == '\0')
			break ;
		i++;
	}
	return (function[i]);
}

char	*check_com(t_cmd_list **cmd_lst, char **function)
{
	int		i;
	int		j;
	int		k;
	char	*input;

	i = 0;
	del_quotes_cmd((*cmd_lst)->head);
	input = (*cmd_lst)->head->input;
	while (i < 8)
	{
		k = 0;
		while (input && ((input[k] >= 9 && input[k] <= 13) || input[k] == ' '))
			k++;
		j = ft_strlen(function[i]);
		if (!ft_strncmp(input + k, function[i], j) && input[j] == '\0')
			break ;
		i++;
	}
	return (function[i]);
}

char	*split_com(char *input)
{
	int	i;

	i = 0;
	while ((input[i] < 9 || input[i] > 13) && input[i] != ' ')
		i++;
	while ((input[i] >= 9 && input[i] <= 13) || input[i] == ' ')
		i++;
	return (input + i);
}
