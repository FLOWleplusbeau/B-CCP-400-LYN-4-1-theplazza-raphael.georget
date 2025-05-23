/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** AReception.hpp
*/

#ifndef ARECEPTION_HPP
    #define ARECEPTION_HPP
    #include "IReception.hpp"
    #include "KitchenManager.hpp"
    #include <iostream>
    #include <sstream>
    #include <string>
    #include <queue>
    #include <algorithm>
    #include <cctype>
    #include <stdexcept>

namespace Reception {
    class AReception : public IReception {
    public:
        AReception(int m, int n, int t);
        ~AReception() override = default;
        void takeCommand(std::string command) final;
        pizza_t &getLastCommand() final;
    protected:
        int                     _multiplier;
        int                     _number;
        int                     _time;
        std::queue<pizza_t>     _kitchen_queue;
        KitchenManager          _kitchenManager;
        PizzaSize parseSize(const std::string& str) final;
        PizzaType parseType(const std::string& str) final;
    };
}

#endif // ARECEPTION_HPP
