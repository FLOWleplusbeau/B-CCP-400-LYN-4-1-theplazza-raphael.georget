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

class ConnectionHandler {
public:
    ConnectionHandler() = default;
    virtual ~ConnectionHandler() = default;
    
    int addConnection(std::unique_ptr<Connection> connection);
    void poll(int timeout = 0);
    void processEvents() { handleRead(); handleWrite(); }
    void removeConnection(int fd);
    bool sendBuffer(int fd, const std::vector<uint8_t>& data);
    void handleRead();
    void handleWrite();
    void cleanDeadConnections();
    void broadcast(const std::vector<uint8_t>& data);
    const std::unordered_map<int, std::unique_ptr<Connection>>& getConnections() const;

private:
    std::unordered_map<int, std::unique_ptr<Connection>> _connections;
    Poller _poller;
};

#endif /* !CONNECTIONHANDLER_HPP_ */
