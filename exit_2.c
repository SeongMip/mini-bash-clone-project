/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 21:20:09 by seongmip          #+#    #+#             */
/*   Updated: 2025/02/03 21:20:40 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_ll_f(char *str)
{
	if (str[0] < '9')
		return (1);
	if (str[1] < '2')
		return (1);
	if (str[2] < '2')
		return (1);
	if (str[3] < '3')
		return (1);
	if (str[4] < '3')
		return (1);
	if (str[5] < '7')
		return (1);
	if (str[6] < '2')
		return (1);
	if (str[7] < '0')
		return (1);
	if (str[8] < '3')
		return (1);
	if (str[9] < '6')
		return (1);
	if (str[10] < '8')
		return (1);
	return (0);
}

static int	check_ll_b(char *str)
{
	if (str[11] < '5')
		return (1);
	if (str[12] < '4')
		return (1);
	if (str[13] < '7')
		return (1);
	if (str[14] < '7')
		return (1);
	if (str[15] < '5')
		return (1);
	if (str[16] < '8')
		return (1);
	if (str[17] < '0')
		return (1);
	if (str[18] <= '7')
		return (1);
	return (0);
}

static int	check_ll_nf(char *str)
{
	if (str[1] < '9')
		return (1);
	if (str[2] < '2')
		return (1);
	if (str[3] < '2')
		return (1);
	if (str[4] < '3')
		return (1);
	if (str[5] < '3')
		return (1);
	if (str[6] < '7')
		return (1);
	if (str[7] < '2')
		return (1);
	if (str[8] < '0')
		return (1);
	if (str[9] < '3')
		return (1);
	if (str[10] < '6')
		return (1);
	return (0);
}

static int	check_ll_nb(char *str)
{
	if (str[11] < '8')
		return (1);
	if (str[12] < '5')
		return (1);
	if (str[13] < '4')
		return (1);
	if (str[14] < '7')
		return (1);
	if (str[15] < '7')
		return (1);
	if (str[16] < '5')
		return (1);
	if (str[17] < '8')
		return (1);
	if (str[18] < '0')
		return (1);
	if (str[19] <= '8')
		return (1);
	return (0);
}

void	check_ll(char *str, int flag, int i)
{
	if (flag == 1 && i == 19)
	{
		if (check_ll_f(str))
			return ;
		if (check_ll_b(str))
			return ;
	}
	if (flag == -1 && i == 20)
	{
		if (check_ll_nf(str))
			return ;
		if (check_ll_nb(str))
			return ;
	}
	if ((flag == 1 && i >= 19) || (flag == -1 && i >= 20))
	{
		ft_putstr_fd("exit: ", 2);
		ft_putstr_fd(str, 2);
		ft_putstr_fd("숫자인자가 필요함\n", 2);
	}
}
