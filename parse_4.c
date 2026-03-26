/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:54 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:14 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	check_quote(char *input, int *i, char quotes[2])
{
	if (input[*i] == '\'' && !quotes[0])
		quotes[0] = '\'';
	else if (input[*i] == '\'' && quotes[0] == input[*i])
	{
		quotes[0] = '\0';
		quotes[1] = '\0';
	}
	else if (input[*i] == '\'' && !quotes[1])
		quotes[1] = '\'';
	else if (input[*i] == '\'' && quotes[1] == input[*i])
		quotes[1] = '\0';
	if (input[*i] == '\"' && !quotes[0])
		quotes[0] = '\"';
	else if (input[*i] == '\"' && quotes[0] == input[*i])
	{
		quotes[0] = '\0';
		quotes[1] = '\0';
	}
	else if (input[*i] == '\"' && !quotes[1])
		quotes[1] = '\"';
	else if (input[*i] == '\"' && quotes[1] == input[*i])
		quotes[1] = '\0';
}
