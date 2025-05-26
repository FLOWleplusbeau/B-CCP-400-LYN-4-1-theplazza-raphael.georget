/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-raphael.georget
** File description:
** KitchenManager
*/

#include "KitchenManager.hpp"

void KitchenManager::dispatchPizza(const Pizza &pizza)
{
    KitchenConnection *kitchen = findAvailableKitchen();
    
    if (!kitchen) {
        kitchen = &createKitchen();
    }
    
    kitchen->sendPizza(pizza);
    _logger.log("Pizza " + pizza.toString() + " dispatched to kitchen " + std::to_string(kitchen->getPid()) + ".");
}

void KitchenManager::update()
{
    _connectionHandler.poll(0);
    _connectionHandler.handleRead();
    _connectionHandler.handleWrite();
    closeInactiveKitchens();
}

size_t KitchenManager::getKitchenCount() const
{
    return _connectionHandler.getConnections().size();
}

void KitchenManager::closeInactiveKitchens()
{
    auto& connections = _connectionHandler.getConnections();
    std::vector<int> toRemove;
    
    for (const auto& pair : connections) {
        auto kitchenConn = dynamic_cast<KitchenConnection*>(pair.second.get());
        if (kitchenConn && !kitchenConn->isAlive()) {
            _logger.log("Removing dead kitchen " + std::to_string(kitchenConn->getPid()));
            toRemove.push_back(pair.first);
        }
    }
    
    for (int fd : toRemove) {
        _connectionHandler.removeConnection(fd);
    }
}

KitchenConnection &KitchenManager::createKitchen()
{
    int fds[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, fds) < 0)
        throw std::runtime_error("socketpair failed");
        
    pid_t pid = fork();
    if (pid == 0) {
        // Child process - run the kitchen
        close(fds[0]);
        Kitchen kitchen(_cookMul, _nbCooks, _restockMs, fds[1]);
        kitchen.run();
        exit(0);
    } else if (pid > 0) {
        // Parent process - create connection
        close(fds[1]);
        auto kitchen = std::make_unique<KitchenConnection>(
            std::make_unique<UnixSocket>(fds[0]), 
            pid, 
            _logger
        );
        _logger.log("Kitchen " + std::to_string(pid) + " opened.");
        
        KitchenConnection &ref = *kitchen;
        _connectionHandler.addConnection(std::move(kitchen));
        return ref;
    } else {
        close(fds[0]);
        close(fds[1]);
        throw std::runtime_error("fork failed");
    }
}

KitchenConnection *KitchenManager::findAvailableKitchen()
{
    auto& connections = _connectionHandler.getConnections();
    for (const auto& pair : connections) {
        auto kitchenConn = dynamic_cast<KitchenConnection*>(pair.second.get());
        if (kitchenConn && kitchenConn->isAlive()) {
            // Check if kitchen has capacity (you can enhance this)
            // For now, return the first alive kitchen
            return kitchenConn;
        }
    }
    return nullptr;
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