NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

HEADERS = codexion.h

SRC = \
	main.c \
	parsing.c \
	init.c \
	init_heap.c \
	cleanup.c \
	time.c \
	logging.c \
	sync.c \
	coder.c \
	coder_cycle.c \
	monitor.c \
	dongles.c \
	dongles_release.c \
	heap.c \
	scheduler.c \
	scheduler_eligibility.c \
	scheduler_deadline.c \
	scheduler_grant.c \
	scheduler_wait.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c $(HEADERS) Makefile
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
