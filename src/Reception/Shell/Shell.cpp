/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Shell.cpp
*/

#include "Shell.hpp"
#include <iostream>
#include <string>
#include <csignal>

namespace Reception {
    std::atomic<bool> Shell::_running(true);

    Shell::Shell(int m, int n, int t) : AReception(m, n, t) {
        std::signal(SIGINT, Shell::signalHandler);
    }

    Shell::~Shell() {
    }

    void Shell::run() {
        std::string input;
        std::cout << "Pizza ordering system started. Type 'exit' to quit.\n";
        std::cout << "> ";
        
        while (std::getline(std::cin, input)) {
            if (input == "exit" || input == "quit") {
                break;
            }
            
            if (!input.empty()) {
                try {
                    takeCommand(input);
                } catch (const std::exception& e) {
                    std::cerr << "Error: " << e.what() << std::endl;
                }
            }
            
            std::cout << "> ";
        }
        
        std::cout << "Shutting down...\n";
        _kitchenManager.waitAll();
    }

    void Shell::signalHandler(int signum) {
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