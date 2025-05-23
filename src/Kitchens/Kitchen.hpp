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
#include <iostream>
#include <sys/types.h>
#include <vector>

class Kitchen {
public:
    explicit Kitchen(int cookMul, int nbCooks, int restockMs, int socketFd)
        : _cookMul(cookMul), _nbCooks(nbCooks),_restockMs(restockMs), _socket(socketFd)
        , _lastActive(std::chrono::steady_clock::now()), _lastRestock(std::chrono::steady_clock::now())
        , _cooks(nbCooks), _stock(), _poller()
        {
            _poller.registerFd(_socket.getFd());
            std::cout << "Kitchen created with " << _nbCooks << " cooks." << std::endl;
        }
    ~Kitchen() {
        std::cout << "Kitchen destroyed." << std::endl;
    };
    void run() {
        std::cout << "Kitchen is running..." << std::endl;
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
        std::cout << "Kitchen stopped running" << std::endl;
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
            std::cout << "Receiving data..." << std::endl;
            std::vector<uint8_t> buffer(1024);
            ssize_t n = _socket.recv(buffer);
            if (n <= 0) {
                _socket.close();
                std::cerr << "Error receiving data" << std::endl;
                continue;
            }
            std::string data(buffer.begin(), buffer.begin() + n);
            std::cout << "Received data: " << data << std::endl;
        }
        std::vector<int> writeFds = _poller.getReadyWriteFds();
        for (int fd : writeFds) {
            if (fd != _socket.getFd()) {
                continue;
            }
        }
    }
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
