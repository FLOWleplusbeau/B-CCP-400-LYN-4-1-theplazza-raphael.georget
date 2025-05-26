/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Shell.cpp
*/

#include "Shell.hpp"

namespace Reception {
    std::atomic<bool> Shell::_running(true);
    Shell::Shell(int m, int n, int t) : AReception(m, n, t)
    {
        std::signal(SIGINT, Shell::signalHandler);
    }

    Shell::~Shell() = default;

    void Shell::run()
    {
        std::string input;

        while (_running) {
            std::cout << "> " << std::flush;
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
            }
        }
    }

    void Shell::signalHandler(int signum)
    {
        if (signum == SIGINT) {
            _running = false;
            std::cout << "Bye 👋" << std::endl;
            exit(0);
        }
    }


    bool Shell::isPizzaCommand(std::string command) {
        return true;
    }
}