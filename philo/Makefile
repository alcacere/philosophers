NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

RM = rm -rf

SRCS_DIR = src/
OBJS_DIR = obj/
BIN_DIR = bin/
INCS_DIR = includes/

SRCS = $(SRCS_DIR)main.c \
       $(SRCS_DIR)parser.c \
       $(SRCS_DIR)error_handler.c \
       $(SRCS_DIR)validation_utils.c \
       $(SRCS_DIR)monitor.c \
       $(SRCS_DIR)routine.c \
       $(SRCS_DIR)time.c \
       $(SRCS_DIR)cleanup.c \
       $(SRCS_DIR)init_simulation.c \
       $(SRCS_DIR)print_msg.c

OBJS = $(patsubst $(SRCS_DIR)%.c, $(OBJS_DIR)%.o, $(SRCS))

CFLAGS += -I$(INCS_DIR)

EXECUTABLE = $(BIN_DIR)$(NAME)

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJS)
	@mkdir -p $(BIN_DIR)
	@$(CC) $(CFLAGS) -o $@ $(OBJS)
	@echo "$(NAME) compiled successfully in $(EXECUTABLE)!"

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	@mkdir -p $(OBJS_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJS_DIR)
	@echo "Objects directory removed."

fclean: clean
	@$(RM) $(BIN_DIR)
	@echo "Binary directory removed."

re: fclean all

.PHONY: all clean fclean re
