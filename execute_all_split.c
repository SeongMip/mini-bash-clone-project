/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_split.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:16 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:33 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static size_t	count_words(const char *s, char c)
{
	size_t	count;
	int		in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
		{
			in_word = 0;
		}
		s++;
	}
	return (count);
}

static char	*create_word(const char *start, size_t len)
{
	char	*word;

	word = (char *)ft_malloc((len + 1) * sizeof(char));
	ft_strncpy(word, start, len);
	word[len] = '\0';
	return (word);
}

static int	next_word(const char **s, char c, const char **start, size_t *len)
{
	*len = 0;
	while (**s == c)
		(*s)++;
	if (**s == '\0')
		return (0);
	*start = *s;
	while (**s && **s != c)
	{
		(*len)++;
		(*s)++;
	}
	return (1);
}

char	**ft_split(char const *s, char c)
{
	size_t		words;
	char		**result;
	size_t		index;
	const char	*start;
	size_t		len;

	if (!s)
		return (NULL);
	words = count_words(s, c);
	result = (char **)ft_malloc((words + 1) * sizeof(char *));
	index = 0;
	while (next_word(&s, c, &start, &len))
	{
		result[index] = create_word(start, len);
		index++;
	}
	result[index] = NULL;
	return (result);
}
