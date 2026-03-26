NAME := minishell
SRCS :=	extraction.c \
        envp.c \
		cd.c\
		cd_2.c\
		echo.c\
		unset.c\
        change_read.c \
        exit.c \
        exit_2.c \
        export.c \
		export_2.c\
		export_3.c\
		export_4.c\
		export_5.c\
        com.c \
        free.c \
        sort.c \
        env_2.c \
        env.c \
        rtn.c \
        word_org.c \
		cmd.c\
		cmd_2.c\
		cmd_3.c\
		execute.c\
		parse.c\
		parse_2.c\
		parse_3.c\
		parse_4.c\
		parse_5.c\
		parse_6.c\
		parse_7.c\
		parse_8.c\
		redir.c\
		redir_2.c\
		heredoc.c\
		heredoc_2.c\
		heredoc_3.c\
		signal.c\
		signal_set.c\
		function.c\
		builtin.c\
		execute_all_apply_redir.c\
		execute_all_argv.c\
		execute_all_argv_utils.c\
		execute_all_child.c\
		execute_all_cmdlist_utils.c\
		execute_all_env.c\
		execute_all_execute.c\
		execute_all_fork.c\
		execute_all_main.c\
		execute_all_parse_redir.c\
		execute_all_path.c\
		execute_all_pipeline.c\
		execute_all_pipes.c\
		execute_all_split.c\
		execute_all_utils.c\
		execute_all_utils2.c\
		static_linkedlist.c\
		static_get.c\
		history.c\
		pwd.c\
        main.c

LIBFT_DIR = libft
LIB = $(LIBFT_DIR)/libft.a

CFLAGS := cc -g -Wall -Wextra -Werror

OBJS := $(SRCS:%.c=%.o)

all : $(NAME)

%.o : %.c 
		@$(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
		make all -C $(LIBFT_DIR)
		@$(CFLAGS) -o $(NAME) $(OBJS) $(LIB) -lreadline

clean :
		@rm -f $(OBJS)
		make clean -C $(LIBFT_DIR)

fclean : clean
		@rm -f $(NAME)
		make fclean -C $(LIBFT_DIR)

re : fclean all 

ac : all clean

.PHONY : all clean fclean re ac
