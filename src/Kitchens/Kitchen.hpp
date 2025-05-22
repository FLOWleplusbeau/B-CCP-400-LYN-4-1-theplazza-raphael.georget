/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Kitchen
*/

#include "../common/UnixSocket.hpp"
#include "CookPool.hpp"
#include "IngredientStock.hpp"
#include <chrono>
#include <iostream>

class Kitchen {
public:
    explicit Kitchen(int cookMul, int nbCooks, int restockMs, int socketFd)
        : _cookMul(cookMul), _nbCooks(nbCooks),_restockMs(restockMs), _socket(socketFd)
        , _lastActive(std::chrono::steady_clock::now()), _lastRestock(std::chrono::steady_clock::now())
        , _cooks(nbCooks), _stock()
        {}
    ~Kitchen() {};
    void run() {
        while (_lastActive + std::chrono::seconds(5) > std::chrono::steady_clock::now()) {
            
            if (_lastRestock + std::chrono::milliseconds(_restockMs) < std::chrono::steady_clock::now()) {
                _stock.restock();
                _lastRestock = std::chrono::steady_clock::now();
                std::cout << "Restocking ingredients..." << std::endl;
                std::cout << _stock.getStock() << std::endl;
            }
        }
    }
private:
    int _cookMul;
    int _nbCooks;
    int _restockMs;
    UnixSocket _socket;
    IngredientStock _stock;
    CookPool _cooks;
    std::chrono::time_point<std::chrono::steady_clock> _lastActive;
    std::chrono::time_point<std::chrono::steady_clock> _lastRestock;
};
