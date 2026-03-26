/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_apply_redir.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:01 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:41:09 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	do_redirect(const char *filename, int flags, int target,
		int ambiguous_flag)
{
	int	fd;

	if (!filename)
	{
		if (ambiguous_flag == 0)
			ft_putstr_fd(" : No such file or directory\n", 2);
		return (0);
	}
	fd = open(filename, flags, 0666);
	if (fd < 0)
	{
		perror(filename);
		return (1);
	}
	if (dup2(fd, target) < 0)
	{
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

static int	apply_single_redirection(t_redir_list *redir, int ambiguous_flag)
{
	if (redir->type == REDIR_IN)
		return (do_redirect(redir->filename, O_RDONLY, STDIN_FILENO,
				ambiguous_flag));
	else if (redir->type == REDIR_OUT_TRUNC)
		return (do_redirect(redir->filename, O_WRONLY | O_CREAT | O_TRUNC,
				STDOUT_FILENO, ambiguous_flag));
	else if (redir->type == REDIR_OUT_APPEND)
		return (do_redirect(redir->filename, O_WRONLY | O_CREAT | O_APPEND,
				STDOUT_FILENO, ambiguous_flag));
	return (0);
}

int	apply_redirections(t_cmd_redir *redir, int ambiguous_flag)
{
	t_redir_list	*cur;

	cur = redir->ordered;
	while (cur)
	{
		if (apply_single_redirection(cur, ambiguous_flag))
			return (1);
		cur = cur->next;
	}
	return (0);
}
