/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_set.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:02 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:26 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sig_pa_set(void)
{
	signal(SIGINT, sig_int_pa);
	signal(SIGQUIT, SIG_IGN);
}

void	sig_ch_set(void)
{
	signal(SIGINT, sig_int_ch);
}

void	sig_fork_set(void)
{
	signal(SIGINT, sig_int_fork);
	signal(SIGQUIT, sig_quit_fork);
	signal(SIGPIPE, SIG_IGN);
}
