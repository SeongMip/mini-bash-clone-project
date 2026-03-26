NAME = libft.a

SRCS = libft.c libft_2.c libft_3.c libft_4.c libft_5.c

OBJS = $(SRCS:.c=.o)

CC = cc
AR = ar rcs
CFLAGS = -Wall -Wextra -Werror

.SILENT:

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

all: $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean

.PHONY : all clean fclean re