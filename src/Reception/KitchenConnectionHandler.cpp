/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ConnectionHandler
*/

#include "KitchenConnectionHandler.hpp"
#include "KitchenConnection.hpp"
#include <vector>

KitchenConnectionHandler::KitchenConnectionHandler() {}
KitchenConnectionHandler::~KitchenConnectionHandler() {}

int KitchenConnectionHandler::addConnection(std::unique_ptr<KitchenConnection> connection) {
    if (!connection)
        return -1;
    
    int fd = connection->getSocket().getFd();
    _connections[fd] = std::move(connection);
    _poller.registerFd(fd);
    return fd;
}

void KitchenConnectionHandler::poll(int timeout) {
    _poller.poll(timeout);
}

void KitchenConnectionHandler::removeConnection(int fd) {
    auto it = _connections.find(fd);
    if (it != _connections.end()) {
        it->second->onClose();
        _connections.erase(it);
        _poller.unregisterFd(fd);
    }
}

bool KitchenConnectionHandler::sendBuffer(int fd, const std::vector<uint8_t>& data) {
    auto it = _connections.find(fd);
    if (it != _connections.end()) {
        it->second->sendBuffer(data);
        return true;
    }
    return false;
}

bool KitchenConnectionHandler::sendPizza(int fd, const Pizza& pizza) {
    auto it = _connections.find(fd);
    if (it != _connections.end()) {
        it->second->sendPizza(pizza);
        return true;
    }
    return false;
}

void KitchenConnectionHandler::handleRead() {
    std::vector<int> readyFds = _poller.getReadyReadFds();
    for (int fd : readyFds) {
        _connections[fd]->onRead();  
    }
}

void KitchenConnectionHandler::handleWrite() {
    std::vector<int> readyFds = _poller.getReadyWriteFds();
    for (int fd : readyFds) {
        _connections[fd]->onWrite();
    }
}

void KitchenConnectionHandler::cleanDeadConnections() {
    for (auto it = _connections.begin(); it != _connections.end();) {
        if (!it->second->isAlive()) {
            it->second->onClose();
            _poller.unregisterFd(it->first);
            it = _connections.erase(it);
        } else {
            ++it;
        }
    }
}

void KitchenConnectionHandler::broadcast(const std::vector<uint8_t>& data) {
    for (auto& pair : _connections) {
        pair.second->getSocket().send(data);
    }
}

const std::unordered_map<int, std::unique_ptr<KitchenConnection>>& KitchenConnectionHandler::getConnections() const {
    return _connections;
}
