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
        _statusCallbackId = _kitchenManager.registerStatusCallback(
            [this](const std::string& status) {
                displayStatusMessage(status);
            }
        );
    }

    Shell::~Shell() {
        _kitchenManager.unregisterStatusCallback(_statusCallbackId);
    }

    void Shell::run() {
        std::string input;
        std::cout << "\033[1;36mPizza ordering system started 🍕 Type 'exit' to quit.\033[0m\n";
        printPrompt();
        while (std::getline(std::cin, input)) {
            if (input == "exit" || input == "quit") {
                break;
            }
            if (!input.empty()) {
                try {
                    if (input == "status") {
                        displayStatus();
                    } else {
                        takeCommand(input);
                    }
                } catch (const std::exception& e) {
                    clearLine();
                    std::cerr << "\033[1;31m❌ Error: " << e.what() << "\033[0m" << std::endl;
                }
            }
            printPrompt();
        }
        std::cout << "\033[1;33mShutting down... 🔄\033[0m\n";
        _kitchenManager.waitAll();
    }

    void Shell::printPrompt() {
        std::cout << "\033[1;32m🍕 > \033[0m" << std::flush;
    }

    void Shell::clearLine() {
        std::cout << "\r\033[K" << std::flush;
    }

    void Shell::displayStatusMessage(const std::string& message) {
        std::cout << "\r\033[K";
        std::cout << "\033[1;34m📊 " << message << "\033[0m" << std::endl;
        printPrompt();
    }

    void Shell::signalHandler(int signum) {
        if (signum == SIGINT) {
            _running = false;
            std::cout << "\n\033[1;33mBye 👋\033[0m" << std::endl;
            exit(0);
        }
    }

    bool Shell::isPizzaCommand(std::string command) {
        return true;
    }

    void Shell::displayStatus() {
        size_t kitchenCount = _kitchenManager.getKitchenCount();
        if (kitchenCount == 0) {
            displayStatusMessage("\033[1;33mNo active kitchens 😴\033[0m");
            return;
        }
        displayStatusMessage("\033[1;32m✅ Status: " + std::to_string(kitchenCount) + " active kitchen" +
            (kitchenCount > 1 ? "s" : "") + " 👨‍🍳\033[0m");
        _kitchenManager.sendStatusRequest();
    }
}
