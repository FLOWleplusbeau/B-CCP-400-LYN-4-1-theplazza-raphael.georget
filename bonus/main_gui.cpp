/*
** EPITECH PROJECT, 2025
** plaza
** File description:
** main_gui
*/

#include <iostream>
#include "../src/Reception/Shell/Shell.hpp"
#include "Window.hpp"
#ifdef __APPLE__
#include "SfmlFix.hpp"
#endif

static bool isNumber(const std::string &s) {
    for (char const &ch : s)
        if (!std::isdigit(ch))
            return (false);
    return (!s.empty());
}

static int toInt(const std::string &str) {
    try {
        size_t idx;
        int num = std::stoi(str, &idx);
        if (idx != str.length()) {
            throw std::invalid_argument("Contains non-digit characters");
        }
        return (num);
    } catch (const std::exception &e) {
        throw std::invalid_argument("Invalid integer: " + str);
    }
}

static void printUsage(const char* programName)
{
    std::cerr
            << "Usage: " << programName << " MULTIPLIER NUMBER TIME [OPTIONS]\n"
            << "WHO SAID ANYTHING ABOUT PIZZAS?\n\n"
            << "Arguments:\n"
            << "MULTIPLIER : Multiplier for the cooking time of the pizzas\n"
            << "NUMBER : The number of cooks per kitchen\n"
            << "TIME : The time in milliseconds, used by the kitchen stock to replace ingredient\n"
            << "Options:\n"
            << "\t[-g | --gui] graphics version\n"
            << std::endl;
}

int main(int argc, char **argv)
{
    bool gui = false;
    std::vector<std::string> args;
    int m, n, t;

    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "-g" || arg == "--gui") {
            gui = true;
        } else {
            args.push_back(arg);
        }
    }
    if (args.size() != 3) {
        printUsage(argv[0]);
        return (84);
    }
    try {
        m = toInt(args[0]);
        n = toInt(args[1]);
        t = toInt(args[2]);
    } catch (const std::invalid_argument &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return (84);
    }
    if (gui) {
        gui::Window window(m, n, t);
        window.run();
        return 0;
    } else {
        Reception::Shell shell(m, n, t);
        shell.run();
    }
    return (0);
}
