/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** Kitchen
*/

#include "Kitchen.hpp"
#include <iostream>
#include <sstream>


Kitchen::Kitchen(int cookMul, int nbCooks, int restockMs, int socketFd)
    : _cookMul(cookMul), _nbCooks(nbCooks), _restockMs(restockMs), _socket(socketFd)
    , _lastActive(std::chrono::steady_clock::now()), _lastRestock(std::chrono::steady_clock::now())
    , _messageBuffer(), _cooks(nbCooks, cookMul, _messageBuffer), _stock(), _poller()
{
    _poller.registerFd(_socket.getFd());
}

void Kitchen::run() {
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
        if (_cooks.getBusyCount() > 0) {
            _lastActive = std::chrono::steady_clock::now();
        }
    }
}

std::string Kitchen::getStatus() {
    std::string status;
    status += "Cooks: " + std::to_string(_cooks.getBusyCount()) + "/" + std::to_string(_nbCooks) + "\n";
    status += "Queue: " + std::to_string(_cooks.getQueueSize()) + "/" + std::to_string(_nbCooks) + "\n";
    status += "Stock: \n" + _stock.getStock();
    return status;
}

void Kitchen::communicate() {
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
        if (!_messageBuffer.hasMessages()) {
            continue;
        }
        auto messages = _messageBuffer.read();
        for (auto &message : messages) {
            message += "\n";
            _socket.send(std::vector<uint8_t>(message.begin(), message.end()));
        }
    }
}

void Kitchen::handleCommand(std::vector<uint8_t> &buffer) {
    std::string data(buffer.begin(), buffer.begin() + buffer.size());
    std::istringstream dataStream(data);
    std::string line;
    
    while (std::getline(dataStream, line)) {
        if (line.empty()) {
            continue;
        }
        
        std::istringstream iss(line);
        std::string firstWord;
        iss >> firstWord;

        _lastActive = std::chrono::steady_clock::now();

        if (firstWord == "STATUS") {
            std::string status = getStatus();
            _socket.send(std::vector<uint8_t>(status.begin(), status.end()));
        } else if (firstWord == "ORDER") {
            std::string typeStr, sizeStr;
            int type, size;
            iss >> typeStr >> sizeStr;
            if (typeStr.empty() || sizeStr.empty()) {
                continue;
            }
            type = std::stoi(typeStr);
            size = std::stoi(sizeStr);
            // if (type < 1 || type > 4 || size < 1 || size > 5) {
            //     std::cerr << "Invalid pizza type or size: " << typeStr << " " << sizeStr << std::endl;
            //     continue;
            // }
            Pizza pizza = Pizza(static_cast<PizzaType>(type), static_cast<PizzaSize>(size));
            if (!_cooks.submit(pizza)) {
                // Handle queue full
                continue;
            }
        } else {
            // Handle unknown command
        }
    }
}
