##
## EPITECH PROJECT, 2025
## Plazza
## File description:
## Makefile
##

NAME		:=	plazza
BUILD_DIR	:=	build

all:
	@cmake -S . -B $(BUILD_DIR)
	@cmake --build $(BUILD_DIR)
	@mv $(BUILD_DIR)/$(NAME) .

clean:
	@cmake --build $(BUILD_DIR) --target clean

fclean:
	@rm -rf $(BUILD_DIR)
	@rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
