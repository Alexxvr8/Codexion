# **************************************************************************** #
#                                  CODEXION                                    #
# **************************************************************************** #

NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread

# --------------------------- ARCHIVOS --------------------------- #

HEADER		= codexion.h

SRCS		= main.c		\
			  parse.c		\
			  init.c		\
			  threads.c		\
			  time.c		\
			  log.c			\
			  heap.c		\
			  heap_utils.c	\
			  dongle.c		\
			  scheduler.c	\
			  acquire.c		\
			  coder.c		\
			  monitor.c		\
			  cleanup.c

OBJ_DIR		= obj
OBJS		= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

# --------------------------- REGLAS --------------------------- #

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c $(HEADER) Makefile | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# --------------------------- LIMPIEZA --------------------------- #

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re