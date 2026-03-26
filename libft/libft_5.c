/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_5.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:40 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/03 20:25:16 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	check_negative(char *str, int *i, int *flag)
{
	if (str[*i] == '+' || str[*i] == '-')
	{
		if (str[*i] == '-')
			*flag = -1;
		(*i)++;
	}
}

int	translate_num(char *str, int *i, int *rtn)
{
	while (str[*i])
	{
		if (str[*i] >= 48 && str[*i] <= 57)
			*rtn += str[*i] - 48;
		else
			break ;
		if (str[*i + 1])
			*rtn = *rtn * 10;
		(*i)++;
	}
	if (!str[*i])
		return (0);
	return (1);
}

void	*ft_memset(void *b, int c, size_t len)
{
	unsigned char	*ptr;

	ptr = (unsigned char *)b;
	while (len--)
		*ptr++ = (unsigned char)c;
	return (b);
}

int	ft_isalnum(int c)
{
	if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A'
			&& c <= 'Z'))
		return (1);
	else
		return (0);
}
