/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Shell.cpp
*/

#include "Shell.hpp"

namespace Reception {

    Shell::Shell(int m, int n, int t) : AReception(m, n, t)
    {
    }

    Shell::~Shell() = default;

    void Shell::run()
    {
        std::string input;

        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, input)) {
                break;
            }
            if (input.empty()) continue;
            if (input == "exit") {
                std::cout << "Bye 👋" << std::endl;
                break;
            }
            if (isPizzaCommand(input)) {
                AReception::takeCommand(input);
                showCommand();
            }
        }
    }

    bool Shell::isPizzaCommand(std::string command) {
        return true;
    }

    void Shell::showCommand() const {
        if (_kitchen_queue.empty())
            return;
        pizza_t pizza = _kitchen_queue.back();
        std::cout   << "PizzaType = " << pizza.type << "\n"
                    << "PizzaSize = " << pizza.size << "\n"
                    << "qte = " << pizza.quantity << "\n"
                    << std::endl;
    }
}
