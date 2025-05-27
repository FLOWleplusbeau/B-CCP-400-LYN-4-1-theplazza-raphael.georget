/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Shell.hpp
*/

#ifndef SHELL_HPP
    #define SHELL_HPP
    #include "../AReception.hpp"
    #include <atomic>


namespace Reception {
    class Shell : public AReception {
        public:
            Shell(int m, int n, int t);
            ~Shell() override;
            void run();
            static void signalHandler(int signum);
        private:
            bool isPizzaCommand(std::string command);
            void displayStatus();
            void printPrompt();
            void clearLine();
            void displayStatusMessage(const std::string& message);
        private:
            static std::atomic<bool> _running;
            int _statusCallbackId;
    };
}

#endif // SHELL_HPP