/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** ConnectionHandler
*/

#ifndef CONNECTIONHANDLER_HPP_
#define CONNECTIONHANDLER_HPP_

#include "../common/communication/Poller.hpp"
#include "KitchenConnection.hpp"
#include <unordered_map>
#include <vector>
#include <memory>

class KitchenConnectionHandler {
public:
    KitchenConnectionHandler();
    ~KitchenConnectionHandler();
    
    int addConnection(std::unique_ptr<KitchenConnection> connection);
    void poll(int timeout = 0);
    void removeConnection(int fd);
    bool sendBuffer(int fd, const std::vector<uint8_t>& data);
    bool sendPizza(int fd, const Pizza& pizza);
    void handleRead();
    void handleWrite();
    void cleanDeadConnections();
    void broadcast(const std::vector<uint8_t>& data);
    const std::unordered_map<int, std::unique_ptr<KitchenConnection>>& getConnections() const;

private:
    std::unordered_map<int, std::unique_ptr<KitchenConnection>> _connections;
    Poller _poller;
};

#endif /* !CONNECTIONHANDLER_HPP_ */
