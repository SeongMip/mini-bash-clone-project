/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:57 by kchoo             #+#    #+#             */
/*   Updated: 2025/02/04 20:40:11 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	pwd(void)
{
	char	*str;
	char	**pwd_ptr;

	str = getcwd(NULL, 0);
	if (str)
	{
		printf("%s\n", str);
		free(str);
		str = NULL;
	}
	else
	{
		pwd_ptr = get_stored_pwd_ptr();
		if (*pwd_ptr)
			printf("%s\n", *pwd_ptr);
	}
}
