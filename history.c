/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   history.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:35 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:56 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	history(void)
{
	HIST_ENTRY	**hislist;
	int			i;

	hislist = history_list();
	i = 0;
	while (hislist[i])
	{
		printf("%d %s\n", i + 1, hislist[i]->line);
		i++;
	}
}
