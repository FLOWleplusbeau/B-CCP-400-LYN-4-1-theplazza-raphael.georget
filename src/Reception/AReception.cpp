/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** AReception.cpp
*/

#include "AReception.hpp"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <sstream>

namespace Reception {
    AReception::AReception(int m, int n, int t) :
    _multiplier(m),
    _number(n),
    _time(t),
    _kitchenManager(m, n, t, _logger)
    {
        _running = true;
        _communicationThread = std::thread([this]() {
            while (_running) {
                _kitchenManager.update();
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
        });
    }

    AReception::~AReception() {
        _running = false;
        if (_communicationThread.joinable()) {
            _communicationThread.join();
        }
    }

    void AReception::takeCommand(std::string command) {
        std::stringstream ss(command);
        std::string token;

        while (std::getline(ss, token, ';')) {
            std::stringstream line(token);
            std::string typeStr, sizeStr, quantityStr;
            line >> typeStr >> sizeStr >> quantityStr;
            if (typeStr.empty() || sizeStr.empty() || quantityStr.empty() || quantityStr[0] != 'x') {
                throw std::invalid_argument("Invalid command format: " + token);
            }
            int quantity = std::stoi(quantityStr.substr(1));
            Pizza pizza(parseType(typeStr), parseSize(sizeStr));
            for (int i = 0; i < quantity; ++i) {
                _kitchenManager.dispatchPizza(pizza);
            }
        }
    }

    PizzaSize AReception::parseSize(const std::string &str) {
        std::string s = str;
        std::transform(s.begin(), s.end(), s.begin(), ::toupper);
        if (s == "S") return S;
        if (s == "M") return M;
        if (s == "L") return L;
        if (s == "XL") return XL;
        if (s == "XXL") return XXL;
        throw std::invalid_argument("Invalid pizza size: " + str);
    }

    PizzaType AReception::parseType(const std::string &str) {
        std::string s = str;
        std::transform(s.begin(), s.end(), s.begin(), ::tolower);
        if (s == "regina") return Regina;
        if (s == "margarita") return Margarita;
        if (s == "americana") return Americana;
        if (s == "fantasia") return Fantasia;
        throw std::invalid_argument("Invalid pizza type: " + str);
    }
}
