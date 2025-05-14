/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Shell.hpp
*/

#ifndef SHELL_HPP
    #define SHELL_HPP
    #include "../AReception.hpp"

namespace Reception {
    class Shell : public AReception {
        public:
            Shell(int m, int n, int t);
            ~Shell() override;
            void run();
        private:
            bool isPizzaCommand(std::string command);
            void showCommand() const;
    };
}

#endif // SHELL_HPP
