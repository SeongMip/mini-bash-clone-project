/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:38 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/29 17:39:50 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	src_len;
	size_t	i;

	src_len = 0;
	while (src[src_len])
		src_len++;
	if (size == 0)
		return (src_len);
	i = 0;
	while (i < (size - 1) && src[i])
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (src_len);
}

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	dst_len;
	size_t	src_len;
	size_t	i;

	dst_len = 0;
	while (dst_len < size && dst[dst_len])
		dst_len++;
	src_len = 0;
	while (src[src_len])
		src_len++;
	if (dst_len == size)
		return (size + src_len);
	i = 0;
	while (src[i] && dst_len + i + 1 < size)
	{
		dst[dst_len + i] = src[i];
		i++;
	}
	dst[dst_len + i] = '\0';
	return (dst_len + src_len);
}

static int	count_digits(long n)
{
	int	count;

	count = 0;
	if (n <= 0)
		count = 1;
	while (n)
	{
		count++;
		n /= 10;
	}
	return (count);
}

char	*ft_itoa(int n)
{
	long	num;
	int		len;
	char	*str;
	int		is_neg;

	num = n;
	len = count_digits(num);
	is_neg = 0;
	if (num < 0)
	{
		is_neg = 1;
		num = -num;
	}
	str = (char *)ft_malloc(sizeof(char) * (len + 1));
	str[len] = '\0';
	while (len--)
	{
		str[len] = (num % 10) + '0';
		num /= 10;
	}
	if (is_neg)
		str[0] = '-';
	return (str);
}

int	ft_atoi(char *str, int *num_err)
{
	int	i;
	int	rtn;
	int	flag;

	i = 0;
	rtn = 0;
	flag = 1;
	check_negative(str, &i, &flag);
	if (translate_num(str, &i, &rtn))
	{
		*num_err = 1;
		return (2);
	}
	check_ll(str, flag, i);
	if (str[i] != '\0' && str[i] != '#')
		return (2);
	rtn = flag * rtn;
	if (rtn >= 256)
		rtn = rtn % 256;
	if (rtn < 0)
		rtn = 256 + rtn % 256;
	return (rtn);
}
