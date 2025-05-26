/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ConnectionHandler
*/

#include "ConnectionHandler.hpp"

void ConnectionHandler::addConnection(std::unique_ptr<Connection> connection) {
    if (!connection)
        return;
    
    int fd = connection->getSocket().getFd();
    _connections[fd] = std::move(connection);
    _poller.registerFd(fd);
}

void ConnectionHandler::poll(int timeout) {
    _poller.poll(timeout);
}

void ConnectionHandler::removeConnection(int fd) {
    auto it = _connections.find(fd);
    if (it != _connections.end()) {
        it->second->onClose();
        _connections.erase(it);
        _poller.unregisterFd(fd);
    }
}

void ConnectionHandler::handleRead() {
    std::vector<int> readyFds = _poller.getReadyReadFds();
    for (int fd : readyFds) {
        _connections[fd]->onRead();  
        if (!_connections[fd]->isAlive()) {
            removeConnection(fd);
        }
    }
}

void ConnectionHandler::handleWrite(int fd) {
    std::vector<int> readyFds = _poller.getReadyWriteFds();
    for (int fd : readyFds) {
        _connections[fd]->onWrite();
        if (!_connections[fd]->isAlive()) {
            removeConnection(fd);
        }
    }
}

void ConnectionHandler::broadcast(const std::vector<uint8_t>& data) {
    for (auto& pair : _connections) {
        pair.second->getSocket().send(data);
    }
}

const std::unordered_map<int, std::unique_ptr<Connection>>& ConnectionHandler::getConnections() const {
    return _connections;
}
