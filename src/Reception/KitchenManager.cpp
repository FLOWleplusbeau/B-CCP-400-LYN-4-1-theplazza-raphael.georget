/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenManager
*/

#include "KitchenManager.hpp"
#include "KitchenConnection.hpp"
#include "../Kitchens/Kitchen.hpp"

void KitchenManager::dispatchPizza(const Pizza &pizza)
{
    int kitchenFd = -1;
    
    kitchenFd = createKitchen();
    std::string message = pizza.getOrderString();
    std::vector<uint8_t> data(message.begin(), message.end());
    _connectionHandler.sendBuffer(kitchenFd, data);
    _logger.log("Pizza " + pizza.toString() + " dispatched to kitchen " + std::to_string(kitchenFd) + ".");
}

void KitchenManager::update()
{
    _connectionHandler.poll(0);
    _connectionHandler.handleRead();
    _connectionHandler.handleWrite();
    _connectionHandler.cleanDeadConnections();
}

size_t KitchenManager::getKitchenCount() const
{
    return _connectionHandler.getConnections().size();
}

int KitchenManager::createKitchen()
{
    int fds[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, fds) < 0)
        throw std::runtime_error("socketpair failed");
        
    pid_t pid = fork();
    if (pid == 0) {
        close(fds[0]);

        // Child process - run the kitchen
        Kitchen kitchen(_cookMul, _nbCooks, _restockMs, fds[1]);
        kitchen.run();
        exit(0);
    } else if (pid > 0) {
        close(fds[1]);

        // Parent process - create connection
        auto kitchen = std::make_unique<KitchenConnection>(
            std::make_unique<UnixSocket>(fds[0]), 
            pid,
            _nbCooks * 2,
            _logger
        );
        _logger.log("Kitchen " + std::to_string(pid) + " opened.");
        
        return _connectionHandler.addConnection(std::move(kitchen));
    } else {
        close(fds[0]);
        close(fds[1]);
        throw std::runtime_error("fork failed");
    }
}

int KitchenManager::findAvailableKitchen()
{
    auto& connections = _connectionHandler.getConnections();
    for (const auto& pair : connections) {
        if (pair.second && pair.second->isAlive()) {
            return pair.first;
        }
    }
    return -1;
}

void KitchenManager::waitAll()
{
    auto& connections = _connectionHandler.getConnections();
    for (const auto& pair : connections) {
        auto kitchenConn = dynamic_cast<KitchenConnection*>(pair.second.get());
        if (kitchenConn && kitchenConn->isAlive()) {
            kitchenConn->wait();
        }
    }
}