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
        std::cout << "Pizza ordering system started. Type 'exit' to quit.\n";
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
                    std::cerr << "Error: " << e.what() << std::endl;
                }
            }
            printPrompt();
        }
        std::cout << "Shutting down...\n";
        _kitchenManager.waitAll();
    }

    void Shell::printPrompt() {
        std::cout << "> " << std::flush;
    }

    void Shell::clearLine() {
        std::cout << "\r\033[K" << std::flush;
    }

    void Shell::displayStatusMessage(const std::string& message) {
        std::cout << "\r\033[K";
        std::cout << message << std::endl;
        printPrompt();
    }

    void Shell::signalHandler(int signum) {
        if (signum == SIGINT) {
            _running = false;
            std::cout << "\nBye 👋" << std::endl;
            exit(0);
        }
    }

    bool Shell::isPizzaCommand(std::string command) {
        return true;
    }

    void Shell::displayStatus() {
        size_t kitchenCount = _kitchenManager.getKitchenCount();
        if (kitchenCount == 0) {
            displayStatusMessage("No active kitchens.");
            return;
        }
        displayStatusMessage("Status: " + std::to_string(kitchenCount) + " active kitchen(s)");
        _kitchenManager.sendStatusRequest();
    }
}
