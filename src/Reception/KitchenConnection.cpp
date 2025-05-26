/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenConnection
*/

#include "KitchenConnection.hpp"
#include <iostream>
#include <sstream>

KitchenConnection::KitchenConnection(std::unique_ptr<ISocket> socket, int pid, Logger &logger)
    : _logger(logger), _pid(pid), Connection(std::move(socket))
{
}

KitchenConnection::~KitchenConnection()
{
}

void KitchenConnection::onRead()
{
    std::vector<uint8_t> buffer(1024);
    ssize_t size = _socket->recv(buffer);
    if (size < 0) {
        std::cerr  << "Error reading from socket" << std::endl;
        _alive = false;
        return;
    }

    if (size == 0) {
        _alive = false;
        return;
    }
    buffer.resize(size);
    std::string message(buffer.begin(), buffer.end());
    std::stringstream ss(message);
    std::string line;
    while (std::getline(ss, line, '\n')) {
        if (!line.empty()) {
            _logger.log("Kitchen " + std::to_string(_pid) + " : " + line);
        }
    }
    return; // Early return as we're handling logging in the loop
    _logger.log("Kitchen " + std::to_string(_pid) + " : " + message);
}

void KitchenConnection::onWrite()
{
}

void KitchenConnection::onClose()
{
    _logger.log("Kitchen " + std::to_string(_pid) + " closed.");
}
