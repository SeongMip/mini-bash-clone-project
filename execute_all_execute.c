/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_execute.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:07 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/26 14:51:00 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_execve_error(const char *cmd)
{
	if (errno == EACCES)
	{
		perror(cmd);
		ft_free_all();
		exit(126);
	}
	else if (errno == ENOENT)
	{
		perror(cmd);
		ft_free_all();
		exit(127);
	}
	else
	{
		perror(cmd);
		ft_free_all();
		exit(126);
	}
}

static void	handle_invalid_path(char *cmd, t_exec_data *data, char *path)
{
	if (!path)
	{
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": command not found\n", 2);
		ft_free_all();
		exit(127);
	}
	if (data->ambiguous_flag == 1)
	{
		ft_free_all();
		exit(127);
	}
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": command not found\n", 2);
	ft_free_all();
	exit(127);
}

static char	*get_full_path(char *cmd, char **envp, t_exec_data *data)
{
	char	*path;

	if (ft_strchr(cmd, '/'))
		return (ft_strdup_execute_all(cmd));
	if (cmd[0] == '\0')
	{
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		ft_free_all();
		exit(127);
	}
	path = find_command_path(cmd, envp);
	if (!path || path[0] == '\0')
	{
		handle_invalid_path(cmd, data, path);
	}
	return (path);
}

static void	execute_external_command(char **cmd_argv, char **envp,
		t_exec_data *data)
{
	char		*cmd;
	char		*full_path;
	struct stat	st;

	cmd = cmd_argv[0];
	full_path = get_full_path(cmd, envp, data);
	if (stat(full_path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": Is a directory\n", 2);
		ft_free_all();
		exit(126);
	}
	if (full_path)
		execve(full_path, cmd_argv, envp);
	handle_execve_error(cmd);
}

void	execute_cmd(char **cmd_argv, char **envp, t_exec_data *data)
{
	char	*function[9];
	int		exit_status;

	if (!cmd_argv || !cmd_argv[0])
	{
		close_and_reset_fds(data);
		ft_free_all();
		exit(0);
	}
	init_function(function);
	if (is_builtin_command(cmd_argv[0], function) == 7)
	{
		close_and_reset_fds(data);
		exit_status = execute_builtin_command(cmd_argv, data);
	}
	else if (is_builtin_command(cmd_argv[0], function))
	{
		exit_status = execute_builtin_command(cmd_argv, data);
		close_and_reset_fds(data);
		ft_free_all();
		exit(exit_status);
	}
	close_and_reset_fds(data);
	signal(SIGPIPE, SIG_DFL);
	execute_external_command(cmd_argv, envp, data);
}
