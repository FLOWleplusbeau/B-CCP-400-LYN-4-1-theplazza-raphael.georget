/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Kitchen
*/

#ifndef KITCHEN_HPP_
#define KITCHEN_HPP_

#include "../common/communication/UnixSocket.hpp"
#include "../common/communication/Poller.hpp"
#include "../common/MessageBuffer.hpp"
#include "CookPool.hpp"
#include "IngredientStock.hpp"
#include <chrono>
#include <cstdint>
#include <sys/types.h>
#include <vector>

class Kitchen {
public:
    explicit Kitchen(int cookMul, int nbCooks, int restockMs, int socketFd);
    ~Kitchen() = default;
    void run();
    std::string getStatus();

private:
    void communicate();
    void handleCommand(std::vector<uint8_t> &buffer);
    
    int _cookMul;
    int _nbCooks;
    int _restockMs;
    std::chrono::time_point<std::chrono::steady_clock> _lastActive;
    std::chrono::time_point<std::chrono::steady_clock> _lastRestock;
    MessageBuffer _messageBuffer;
    UnixSocket _socket;
    Poller _poller;
    IngredientStock _stock;
    CookPool _cooks;
};

#endif /* !KITCHEN_HPP_ */
