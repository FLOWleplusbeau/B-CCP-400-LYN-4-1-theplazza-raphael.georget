/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ConnectionHandler
*/

#ifndef CONNECTIONHANDLER_HPP_
#define CONNECTIONHANDLER_HPP_

#include "Poller.hpp"
#include "Connection.hpp"
#include <unordered_map>
#include <vector>
#include <memory>
#include <iostream>


class ConnectionHandler {
public:
    ConnectionHandler() = default;
    virtual ~ConnectionHandler() = default;
    
    void addConnection(std::unique_ptr<Connection> connection) {
        if (!connection)
            return;
        
        int fd = connection->getSocket().getFd();
        _connections[fd] = std::move(connection);
        _poller.registerFd(fd);
        std::cout << "Connection added" << std::endl;
    }

    void poll(int timeout = 0) {
        _poller.poll(timeout);
    }
    
    void removeConnection(int fd) {
        auto it = _connections.find(fd);
        if (it != _connections.end()) {
            it->second->onClose();
            _connections.erase(it);
            _poller.unregisterFd(fd);
            std::cout << "Connection removed" << std::endl;
        }
    }
    
    void handleRead() {
        std::vector<int> readyFds = _poller.getReadyReadFds();
        for (int fd : readyFds) {
            _connections[fd]->onRead();  
            if (!_connections[fd]->isAlive()) {
                removeConnection(fd);
            }
        }
    }
    
    void handleWrite(int fd) {
        std::vector<int> readyFds = _poller.getReadyWriteFds();
        for (int fd : readyFds) {
            _connections[fd]->onWrite();
            if (!_connections[fd]->isAlive()) {
                removeConnection(fd);
            }
        }
    }
    
    void broadcast(const std::vector<uint8_t>& data) {
        for (auto& pair : _connections) {
            pair.second->getSocket().send(data);
        }
    }
    
    const std::unordered_map<int, std::unique_ptr<Connection>>& getConnections() const {
        return _connections;
    }

private:
    std::unordered_map<int, std::unique_ptr<Connection>> _connections;
    Poller _poller;
};

#endif /* !CONNECTIONHANDLER_HPP_ */
