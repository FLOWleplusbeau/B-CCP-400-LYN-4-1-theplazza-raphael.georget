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
#include "CookPool.hpp"
#include "IngredientStock.hpp"
#include <chrono>
#include <cstdint>
#include <sys/types.h>
#include <vector>
#include <sstream>

class Kitchen {
public:
    explicit Kitchen(int cookMul, int nbCooks, int restockMs, int socketFd)
        : _cookMul(cookMul), _nbCooks(nbCooks),_restockMs(restockMs), _socket(socketFd)
        , _lastActive(std::chrono::steady_clock::now()), _lastRestock(std::chrono::steady_clock::now())
        , _cooks(nbCooks), _stock(), _poller()
        {
            _poller.registerFd(_socket.getFd());
        }
    ~Kitchen() {};
    void run() {
        while (_lastActive + std::chrono::seconds(5) > std::chrono::steady_clock::now()) {
            communicate();
            if (_lastRestock + std::chrono::milliseconds(_restockMs) < std::chrono::steady_clock::now()) {
                // _stock.restock();
                // _lastRestock = std::chrono::steady_clock::now();
                // _cooks.submit(Pizza(PizzaType::Regina, PizzaSize::S));
                // _cooks.submit(Pizza(PizzaType::Margarita, PizzaSize::M));
                // _cooks.submit(Pizza(PizzaType::Americana, PizzaSize::L));
                // std::cout << getStatus() << std::endl;
            }
        }
    }

    std::string getStatus() {
        std::string status;
        status += "Cooks: " + std::to_string(_cooks.getBusyCount()) + "/" + std::to_string(_nbCooks) + "\n";
        status += "Queue: " + std::to_string(_cooks.getQueueSize()) + "/" + std::to_string(_nbCooks) + "\n";
        status += "Stock: \n" + _stock.getStock();
        return status;
    }
private:
    void communicate() {
        _poller.poll(0);
        std::vector<int> fds = _poller.getReadyReadFds();
        for (int fd : fds) {
            if (fd != _socket.getFd()) {
                continue;
            }
            std::vector<uint8_t> buffer(1024);
            ssize_t n = _socket.recv(buffer);
            if (n <= 0) {
                _socket.close();
                continue;
            }
            handleCommand(buffer);
        }
        std::vector<int> writeFds = _poller.getReadyWriteFds();
        for (int fd : writeFds) {
            if (fd != _socket.getFd()) {
                continue;
            }
        }
    }

    void handleCommand(std::vector<uint8_t> &buffer) {
        std::string data(buffer.begin(), buffer.begin() + buffer.size());
        std::istringstream iss(data);
        std::string firstWord;
        iss >> firstWord;

        _lastActive = std::chrono::steady_clock::now();

        if (firstWord == "STATUS") {
            std::string status = getStatus();
            _socket.send(std::vector<uint8_t>(status.begin(), status.end()));
        } else if (firstWord == "ORDER") {
            std::cout << "Received order: " << data << std::endl;
            std::string typeStr, sizeStr;
            int type, size;
            iss >> typeStr >> sizeStr;
            if (typeStr.empty() || sizeStr.empty()) {
                return;
            }
            type = std::stoi(typeStr);
            size = std::stoi(sizeStr);
            if (type < 1 || type > 4 || size < 1 || size > 5) {
                std::cerr << "Invalid pizza type or size: " << typeStr << " " << sizeStr << std::endl;
                return;
            }
            Pizza pizza = Pizza(static_cast<PizzaType>(type), static_cast<PizzaSize>(size));
            if (!_cooks.submit(pizza)) {
                // Handle queue full
                return;
            }
        } else {
            // Handle unknown command
        }
    };
    int _cookMul;
    int _nbCooks;
    int _restockMs;
    std::chrono::time_point<std::chrono::steady_clock> _lastActive;
    std::chrono::time_point<std::chrono::steady_clock> _lastRestock;
    UnixSocket _socket;
    Poller _poller;
    IngredientStock _stock;
    CookPool _cooks;
};

#endif /* !KITCHEN_HPP_ */
