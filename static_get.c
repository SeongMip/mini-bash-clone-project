/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   static_get.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 12:21:10 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/05 13:17:16 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	*get_sig_c(void)
{
	static int	i = 0;

	return (&i);
}

int	*get_fd(void)
{
	static int	fd = -1;

	return (&fd);
}

int	*is_forked(void)
{
	static int	i = 0;

	return (&i);
}

char	**get_stored_pwd_ptr(void)
{
	static char	*pwd = NULL;

	return (&pwd);
}

void	update_stored_pwd(void)
{
	char	*new_pwd;
	char	**pwd_ptr;

	new_pwd = getcwd(NULL, 0);
	pwd_ptr = get_stored_pwd_ptr();
	if (new_pwd)
	{
		*pwd_ptr = ft_strdup(new_pwd);
		free(new_pwd);
	}
}
