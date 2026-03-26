/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:13:01 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/27 12:09:38 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sig_int_pa(int sig)
{
	(void)sig;
	printf("\n");
	*get_sig_c() = 130;
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	sig_int_ch(int sig)
{
	(void)sig;
	close(*get_fd());
	printf("\n");
	ft_free_all();
	exit(130);
}

void	sig_int_fork(int sig)
{
	(void)sig;
	printf("\n");
}

void	sig_quit_fork(int sig)
{
	(void)sig;
	printf("Quit\n");
}
