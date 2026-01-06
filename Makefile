# **************************************************************************** #
#                                                                              #
#                                  MINISHELL                                   #
#                                                                              #
# **************************************************************************** #

NAME		= minishell

### ------------------------- COMPILER CONFIGURATION ----------------------- ###
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g3

### ------------------------ PROJECT DIRECTORIES --------------------------- ###
SRC_DIR		= src
INC_DIR		= include
LIBFT_DIR	= Libft

### ------------------------ SOURCE SUBDIRECTORIES ------------------------- ###
BUILTIN_DIR		= $(SRC_DIR)/builtin
EXEC_DIR		= $(SRC_DIR)/exec
EXPANSION_DIR	= $(SRC_DIR)/expansion
PARSING_DIR		= $(SRC_DIR)/parsing
SHELL_DIR		= $(SRC_DIR)/shell
UTILS_DIR		= $(SRC_DIR)/utils

### ---------------------------- SOURCE FILES ------------------------------ ###
SRC_FILES	= $(SRC_DIR)/main.c \
			  $(BUILTIN_DIR)/builtin_utils.c \
			  $(BUILTIN_DIR)/ft_cd.c \
			  $(BUILTIN_DIR)/ft_echo.c \
			  $(BUILTIN_DIR)/ft_env.c \
			  $(BUILTIN_DIR)/ft_exit.c \
			  $(BUILTIN_DIR)/ft_export.c \
			  $(BUILTIN_DIR)/ft_pwd.c \
			  $(BUILTIN_DIR)/ft_unset.c \
			  $(EXEC_DIR)/apply_redirections.c \
			  $(EXEC_DIR)/execute_cmd.c \
			  $(EXEC_DIR)/execute_pipeline.c \
			  $(EXEC_DIR)/execute_pipeline_02.c \
			  $(EXEC_DIR)/execute_utils.c \
			  $(EXEC_DIR)/heredoc.c \
			  $(EXEC_DIR)/heredoc_utils.c \
			  $(EXEC_DIR)/process.c \
			  $(EXEC_DIR)/process_utils.c \
			  $(EXPANSION_DIR)/expansion.c \
			  $(PARSING_DIR)/lexer.c \
			  $(PARSING_DIR)/lexer_utils.c \
			  $(PARSING_DIR)/lexer_utils_02.c \
			  $(PARSING_DIR)/parse_input.c \
			  $(PARSING_DIR)/parser.c \
			  $(PARSING_DIR)/parser_utils.c \
			  $(PARSING_DIR)/quote_utils.c \
			  $(PARSING_DIR)/quote_utils_02.c \
			  $(SHELL_DIR)/init_shell.c \
			  $(UTILS_DIR)/cleanup.c \
			  $(UTILS_DIR)/debug_print.c \
			  $(UTILS_DIR)/env_utils.c \
			  $(UTILS_DIR)/env_utils_02.c \
			  $(UTILS_DIR)/errors.c \
			  $(UTILS_DIR)/general.c \
			  $(UTILS_DIR)/path_utils.c \
			  $(UTILS_DIR)/signals.c

### --------------------------- OBJECT FILES ------------------------------- ###
OBJS		= $(SRC_FILES:.c=.o)

### ----------------------------- LIBRARIES -------------------------------- ###
LIBFT		= $(LIBFT_DIR)/libft.a

### ------------------------------ COLORS ---------------------------------- ###
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
RESET		= \033[0m

### ----------------------------- RULES ------------------------------------ ###
all: $(LIBFT) $(NAME)

### --------------------------- LIBFT COMPILATION -------------------------- ###
$(LIBFT):
	@echo "$(YELLOW)Compiling Libft...$(RESET)"
	@$(MAKE) -C $(LIBFT_DIR)

### ------------------------- MINISHELL COMPILATION ------------------------ ###
$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft -lreadline -o $(NAME)
	@echo "$(GREEN)✅ Minishell built successfully!$(RESET)"

### ----------------------- OBJECT FILE COMPILATION ------------------------ ###
%.o: %.c
	@$(CC) $(CFLAGS) -I$(INC_DIR) -I$(LIBFT_DIR) -c $< -o $@

### ---------------------------- CLEAN RULES ------------------------------- ###
clean:
	@$(MAKE) -C $(LIBFT_DIR) clean
	@rm -f $(OBJS)
	@echo "$(YELLOW)🧹 Cleaned object files$(RESET)"

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)
	@echo "$(YELLOW)🧼 Full clean complete$(RESET)"

### ---------------------------- REBUILD RULE ------------------------------ ###
re: fclean all

.PHONY: all clean fclean re