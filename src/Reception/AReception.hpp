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
    #include <atomic>
    #include <string>
    #include "../common/Logger.hpp"
    #include <thread>

namespace Reception {
    class AReception : public IReception {
    public:
        AReception(int m, int n, int t);
        ~AReception() override;
        void takeCommand(std::string command) final;
    protected:
        int                     _multiplier;
        int                     _number;
        int                     _time;
        std::atomic<bool>       _running;
        std::thread             _communicationThread;
        KitchenManager          _kitchenManager;
        Logger                  _logger;
        PizzaSize parseSize(const std::string& str) final;
        PizzaType parseType(const std::string& str) final;
    };
}

#endif // ARECEPTION_HPP
