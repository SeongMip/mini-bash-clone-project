/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_all_path.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:10:13 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/27 19:25:41 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*create_full_path(char *dir, char *cmd_name)
{
	char	*tmp_path;
	size_t	len;

	len = ft_strlen(dir) + ft_strlen(cmd_name) + 2;
	tmp_path = ft_malloc(len);
	ft_strlcpy(tmp_path, dir, len);
	ft_strlcat(tmp_path, "/", len);
	ft_strlcat(tmp_path, cmd_name, len);
	return (tmp_path);
}

static char	*search_in_paths(char *cmd_name, char **paths)
{
	char	*tmp_path;
	int		i;

	i = 0;
	while (paths[i])
	{
		tmp_path = create_full_path(paths[i], cmd_name);
		if (access(tmp_path, X_OK) == 0)
			return (tmp_path);
		i++;
	}
	return (NULL);
}

static char	*get_path_env(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

static char	*handle_absolute_path(char *cmd_name, char **paths)
{
	char	*full_cmd_path;

	(void)paths;
	full_cmd_path = NULL;
	if (access(cmd_name, X_OK) == 0)
		full_cmd_path = ft_strdup_execute_all(cmd_name);
	return (full_cmd_path);
}

char	*find_command_path(char *cmd_name, char **envp)
{
	char	*path_env;
	char	**paths;
	char	*full_cmd_path;

	if (!envp)
		return (NULL);
	path_env = get_path_env(envp);
	if (!path_env)
		return (path_error(cmd_name));
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	if (ft_strchr(cmd_name, '/'))
		return (handle_absolute_path(cmd_name, paths));
	full_cmd_path = search_in_paths(cmd_name, paths);
	return (full_cmd_path);
}
