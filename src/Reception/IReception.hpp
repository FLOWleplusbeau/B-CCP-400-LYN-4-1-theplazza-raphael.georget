/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** IReception.hpp
*/

#ifndef IRECEPTION_HPP
    #define IRECEPTION_HPP
#include <string>
#include <memory>
#include "../common/Pizza.hpp"

namespace Reception {
    class IReception {
    public:
        virtual ~IReception() = default;
        virtual void takeCommand(std::string command) = 0;
        virtual pizza_t &getLastCommand() = 0;
    protected:
        virtual PizzaSize parseSize(const std::string& str) = 0;
        virtual PizzaType parseType(const std::string& str) = 0;
    };
};

#endif //IRECEPTION_HPP
