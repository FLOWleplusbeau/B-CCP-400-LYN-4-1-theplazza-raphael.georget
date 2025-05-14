/*
** EPITECH PROJECT, 2025
** plaza
** File description:
** main
*/

#include "plazza.hpp"

void printUsage(const char* programName)
{
    std::cerr
        << "Usage: " << programName << " [MULTIPLIER] [NUMBER] [TIME]\n"
        << "WHO SAID ANYTHING ABOUT PIZZAS?\n\n"
        << "Arguments:\n"
        << "Options:\n"
        << "[MULTIPLIER] : Multiplier for the cooking time of the pizzas\n"
        << "[NUMBER] : The number of cooks per kitchen\n"
        << "[TIME] : The time in milliseconds, used by the kitchen stock to replace ingredient\n"
    << std::endl;
}

int main(int ac, char **av)
{
    if (ac != 4) {
        printUsage(av[0]);
        return (84);
    }
    return (0);
}
