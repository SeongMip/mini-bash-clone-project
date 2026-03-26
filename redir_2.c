/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:58 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/27 19:35:39 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	set_read_fd(t_rtn_list **rtn_lst)
{
	if ((*rtn_lst)->read_fd > 0)
	{
		if (dup2((*rtn_lst)->fd[0], 0) < 0)
			exit(1);
		close((*rtn_lst)->read_fd);
		(*rtn_lst)->read_fd = -1;
	}
}

static void	set_write_fd(t_rtn_list **rtn_lst)
{
	if ((*rtn_lst)->write_fd > 0)
	{
		if (dup2((*rtn_lst)->fd[1], 1) < 0)
			exit(1);
		close((*rtn_lst)->write_fd);
		(*rtn_lst)->write_fd = -1;
	}
}

int	in_redir(t_cmd_list **cmd_lst, t_cmd **cmd, t_rtn_list **rtn_lst)
{
	t_cmd	*next;
	t_cmd	*prev;

	next = (*cmd)->next;
	del_quotes_cmd(next);
	set_read_fd(rtn_lst);
	(*rtn_lst)->read_fd = open(next->input, O_RDONLY);
	if ((*rtn_lst)->read_fd < 0)
	{
		perror(next->input);
		free_cmd_list(cmd_lst);
		(*rtn_lst)->exit_stat = 1;
		return (1);
	}
	if (dup2((*rtn_lst)->read_fd, 0) < 0)
		return (1);
	close((*rtn_lst)->read_fd);
	sort_cmd(cmd_lst, cmd, &next, &prev);
	return (0);
}

int	out_redir(t_cmd_list **cmd_lst, t_cmd **cmd, t_rtn_list **rtn_lst)
{
	t_cmd	*next;
	t_cmd	*prev;

	next = (*cmd)->next;
	del_quotes_cmd(next);
	set_write_fd(rtn_lst);
	(*rtn_lst)->write_fd = open(next->input, O_RDWR | O_CREAT | O_TRUNC, 0644);
	if ((*rtn_lst)->write_fd < 0)
	{
		perror(next->input);
		free_cmd_list(cmd_lst);
		(*rtn_lst)->exit_stat = 1;
		return (1);
	}
	if (dup2((*rtn_lst)->write_fd, 1) < 0)
		return (1);
	close((*rtn_lst)->write_fd);
	sort_cmd(cmd_lst, cmd, &next, &prev);
	return (0);
}

int	ap_redir(t_cmd_list **cmd_lst, t_cmd **cmd, t_rtn_list **rtn_lst)
{
	t_cmd	*next;
	t_cmd	*prev;

	next = (*cmd)->next;
	del_quotes_cmd(next);
	set_write_fd(rtn_lst);
	(*rtn_lst)->write_fd = open(next->input, O_RDWR | O_CREAT | O_APPEND, 0644);
	if ((*rtn_lst)->write_fd < 0)
	{
		perror(">>");
		free_cmd_list(cmd_lst);
		(*rtn_lst)->exit_stat = 1;
		return (1);
	}
	if (dup2((*rtn_lst)->write_fd, 1) < 0)
		return (1);
	close((*rtn_lst)->write_fd);
	sort_cmd(cmd_lst, cmd, &next, &prev);
	return (0);
}
