/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kchoo <kchoo@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:12:42 by kchoo             #+#    #+#             */
/*   Updated: 2025/01/24 16:42:06 by kchoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	change_sig_c(t_rtn_list **rtn_lst)
{
	if (*get_sig_c() == 130)
	{
		*get_sig_c() = 0;
		(*rtn_lst)->exit_stat = 130;
	}
}

static void	set_start(int argc, char **argv, char *envp[], t_env_list *env_lst)
{
	(void)argc;
	(void)argv;
	using_history();
	dup_envp(envp, env_lst);
	sig_pa_set();
}

static void	set_start_2(t_rtn_list **rtn_lst, t_cmd_list **cmd_lst,
		t_env_list *env_lst)
{
	*rtn_lst = NULL;
	init_rtn_list(rtn_lst, env_lst);
	*cmd_lst = NULL;
}

int	main(int argc, char **argv, char *envp[])
{
	char		*input;
	t_env_list	env_lst;
	t_rtn_list	*rtn_lst;
	t_cmd_list	*cmd_lst;

	set_start(argc, argv, envp, &env_lst);
	set_start_2(&rtn_lst, &cmd_lst, &env_lst);
	while (1)
	{
		input = readline("$ ");
		if (!input)
			ft_exit_0(&rtn_lst);
		init_cmd_list(&cmd_lst);
		change_sig_c(&rtn_lst);
		rl_on_new_line();
		if (input[0] != '\0')
		{
			add_history(input);
			if (ft_execute(input, &rtn_lst, &env_lst, &cmd_lst))
				if (rtn_lst->exit_stat != 2)
					rtn_lst->exit_stat = 1;
		}
		free_rtn_cmd(&rtn_lst, &cmd_lst);
	}
	ft_exit_1();
}
