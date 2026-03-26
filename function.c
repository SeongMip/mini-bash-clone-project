/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:31 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:49 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_function(char *function[9])
{
	function[0] = "history";
	function[1] = "cd";
	function[2] = "echo";
	function[3] = "pwd";
	function[4] = "export";
	function[5] = "unset";
	function[6] = "env";
	function[7] = "exit";
	function[8] = NULL;
}
