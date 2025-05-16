##
## EPITECH PROJECT, 2024
## makefile
## File description:
## day10
##

SRC = src/main.c 							\
	  src/op.c								\
	  src/free.c							\
	  src/lib/my_strlen.c					\
	  src/lib/mini_printf.c 				\
	  src/lib/my_put_nbr.c 					\
	  src/lib/my_putchar.c 					\
	  src/lib/my_put_str.c 					\
	  src/lib/my_strcmp.c 					\
	  src/lib/my_getnbr.c 					\
	  src/corewar/take_champ_code.c 		\
	  src/corewar/init_vm.c 				\
	  src/corewar/load_champ_in_memo.c 		\
	  src/corewar/execute_process.c 		\
	  src/corewar/live_and_dead.c 			\
	  src/corewar/recup_args.c				\
	  src/corewar/get_args.c 				\
	  src/corewar/dump.c 		 			\
	  src/corewar/load_all_champ.c 			\
	  src/corewar/check_id.c 				\
	  src/instruction/op_ld.c				\
	  src/instruction/op_st.c				\
	  src/instruction/op_live.c 			\
	  src/instruction/op_add.c				\
	  src/instruction/op_and.c 				\
	  src/instruction/op_sub.c				\
	  src/instruction/op_zjmp.c				\
	  src/instruction/op_ldi.c				\
	  src/instruction/op_or.c 				\
	  src/instruction/op_xor.c 				\
	  src/instruction/op_lld.c				\
	  src/instruction/op_lldi.c				\
	  src/instruction/op_fork.c 			\
	  src/instruction/op_sti.c				\
	  src/instruction/op_aff.c				\
	  src/instruction/op_lfork.c 			\

# ========================
#        COLORS
# ========================
RESET   = \033[0m
BOLD    = \033[1m
RED     = \033[31m
GREEN   = \033[32m
YELLOW  = \033[33m
BLUE    = \033[34m
CYAN    = \033[36m

# ========================
#       COMPILATION
# ========================
CC = gcc
AR = ar rc
CFLAGS  = -Wall -Wextra -lcrypt -lm -g -I./include
SRC_DIR = src
OBJ     = $(SRC:.c=.o)
NAME    = corewar

# ========================
#        RULES
# ========================
all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(YELLOW)🔨 Creating archive $(NAME)...$(RESET)"
	@$(CC) -o $(NAME) $(OBJ)
	@echo "$(GREEN)✅ Build successful!$(RESET)"

%.o: %.c
	@echo "$(CYAN)📝 Compiling: $<$(RESET)"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "$(RED)🗑️  Removing object files...$(RESET)"
	@rm -f $(OBJ)

fclean: clean
	@echo "$(RED)🚮 Removing executable...$(RESET)"
	@rm -f $(NAME)

re: fclean all
