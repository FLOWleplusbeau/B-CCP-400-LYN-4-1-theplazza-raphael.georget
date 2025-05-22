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

clean_coverage:
	$(RM) *.gcda *.gcno
	$(RM) $(shell find . -name "*.gcda")
	$(RM) $(shell find . -name "*.gcno")

tests_run: clean_coverage
	@cmake -S . -B $(BUILD_DIR)
	@cmake --build $(BUILD_DIR) --target test_reception
	@cd $(BUILD_DIR) && ./test_reception --verbose
	gcovr --exclude-throw-branches --exclude-unreachable-branches \
	-e tests/ -b


clean:
	@cmake --build $(BUILD_DIR) --target clean

fclean:
	@rm -rf $(BUILD_DIR)
	@rm -rf $(NAME)
	@rm -rf $(BONUS_NAME)

re: fclean all

.PHONY: all clean fclean re bonus tests_run clean_coverage

