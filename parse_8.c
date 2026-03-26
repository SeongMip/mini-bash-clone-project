/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_8.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 13:13:49 by seongmip          #+#    #+#             */
/*   Updated: 2025/02/04 13:44:57 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	del_argv_qq(char *argv, char **str, char *quotes, int *j)
{
	int	q[2];

	set_parse_space(quotes, str, q);
	while (argv[*j])
	{
		if (q[1] < *j)
			set_quotes(quotes, q, 1);
		if (q[1] == 2147483647)
			check_quotes(argv, *j, quotes);
		if (*quotes && q[0] == -1)
			argv_end_quotes(argv, *j, quotes, q);
		if (q[1] == 2147483647)
			*str = ft_strcjoin(*str, argv[*j]);
		else if (q[0] != -1 && q[1] != 2147483647 && *j > q[0] && *j < q[1])
			*str = ft_strcjoin(*str, argv[*j]);
		(*j)++;
	}
}
