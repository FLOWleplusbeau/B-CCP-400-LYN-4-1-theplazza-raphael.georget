/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ConnectionHandler
*/

#ifndef CONNECTIONHANDLER_HPP_
#define CONNECTIONHANDLER_HPP_

#include "Connection.hpp"
#include <unordered_map>
#include <vector>
#include <memory>

class ConnectionHandler {
public:
    ConnectionHandler() = default;
    virtual ~ConnectionHandler() = default;
    
    void addConnection(std::unique_ptr<Connection> connection) {
        if (!connection)
            return;
        
        int fd = connection->getSocket().getFd();
        _connections[fd] = std::move(connection);
    }
    
    void removeConnection(int fd) {
        auto it = _connections.find(fd);
        if (it != _connections.end()) {
            it->second->onClose();
            _connections.erase(it);
        }
    }
    
    void handleRead(int fd) {
        auto it = _connections.find(fd);
        if (it != _connections.end()) {
            it->second->onRead();
            
            if (!it->second->isAlive()) {
                removeConnection(fd);
            }
        }
    }
    
    void handleWrite(int fd) {
        auto it = _connections.find(fd);
        if (it != _connections.end()) {
            it->second->onWrite();
            
            if (!it->second->isAlive()) {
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
};

#endif /* !CONNECTIONHANDLER_HPP_ */
