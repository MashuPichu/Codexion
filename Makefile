NAME		= codexion
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
INCLUDES	= -I.

SRC_DIR		= .
OBJ_DIR		= obj

SRCS		= Codexion.c \
			  parsing.c \
			  init.c \
			  Coders.c \
			  dongle.c \
			  monitor.c \
			  heap.c \
			  log.c \
			  time.c

OBJS		= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re