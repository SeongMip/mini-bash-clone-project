/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:36 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/27 15:16:19 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_join(char *s1, char *s2, char *str)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (s1)
	{
		while (s1[i])
		{
			str[i] = s1[i];
			i++;
		}
	}
	if (s2)
	{
		while (s2[j])
		{
			str[i + j] = s2[j];
			j++;
		}
	}
	str[i + j] = '\0';
}

char	*ft_strjoin(char *s1, char *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	char	*str;

	if (s1)
		s1_len = ft_strlen(s1);
	else
		s1_len = 0;
	if (s2)
		s2_len = ft_strlen(s2);
	else
		s2_len = 0;
	str = (char *)ft_malloc(sizeof(char) * (s1_len + s2_len + 1));
	ft_join(s1, s2, str);
	return (str);
}

char	*ft_strcjoin(char *s, char c)
{
	size_t	s_len;
	size_t	i;
	char	*str;

	s_len = ft_strlen(s);
	str = (char *)ft_malloc(sizeof(char) * (s_len + 2));
	i = 0;
	if (s)
	{
		while (s[i])
		{
			str[i] = s[i];
			i++;
		}
	}
	str[i] = c;
	str[i + 1] = '\0';
	return (str);
}

char	*ft_strdup(char *s)
{
	int		i;
	char	*str;

	i = 0;
	if (s[0] == '\0')
		i = 0;
	else
	{
		while (s[i])
			i++;
	}
	str = (char *)ft_malloc(sizeof(char) * i + 1);
	i = 0;
	while (s[i])
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}
