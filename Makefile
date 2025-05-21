##
## EPITECH PROJECT, 2025
## Plazza
## File description:
## Makefile
##

NAME		:=	plazza
BONUS_NAME	:=	plazza_gui
BUILD_DIR	:=	build

all:
	@cmake -S . -B $(BUILD_DIR)
	@cmake --build $(BUILD_DIR) --target $(NAME)
	@mv $(BUILD_DIR)/$(NAME) .

bonus:
	@cmake -S . -B $(BUILD_DIR)
	@cmake --build $(BUILD_DIR) --target $(BONUS_NAME)
	@mv $(BUILD_DIR)/$(BONUS_NAME) .

clean:
	@cmake --build $(BUILD_DIR) --target clean

fclean:
	@rm -rf $(BUILD_DIR)
	@rm -rf $(NAME)
	@rm -rf $(BONUS_NAME)

re: fclean all

.PHONY: all clean fclean re bonus

