/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenConnection
*/

#include "KitchenConnection.hpp"

KitchenConnection::KitchenConnection(std::unique_ptr<ISocket> socket, int pid, Logger &logger)
    : _logger(logger), _pid(pid), Connection(std::move(socket))
{
}

KitchenConnection::~KitchenConnection()
{
}

void KitchenConnection::onRead()
{
    std::vector<uint8_t> buffer;
    ssize_t size = _socket->recv(buffer);
    if (size <= 0) {
        _alive = false;
    }
}

void KitchenConnection::onWrite()
{
}

void KitchenConnection::onClose()
{
    _logger.log("Kitchen " + std::to_string(_pid) + " closed.");
}
