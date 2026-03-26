/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_read.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:09:44 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:40:52 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*change_read(char *input)
{
	char	*s;
	int		i;

	i = 0;
	s = NULL;
	while (input[i] && ((input[i] < 9 || input[i] > 13) && input[i] != ' '))
	{
		s = ft_strcjoin(s, input[i]);
		i++;
	}
	return (s);
}
